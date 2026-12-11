/*_############################################################################
  _## 
  _##  uxsnmp.cpp  
  _##
  _##  SNMP++ v4.0
  _##  -----------------------------------------------
  _##  Copyright (c) 2001-2026 Jochen Katz, Frank Fock
  _##
  _##  This software is based on SNMP++2.6 from Hewlett Packard:
  _##  
  _##    Copyright (c) 1996
  _##    Hewlett-Packard Company
  _##  
  _##  ATTENTION: USE OF THIS SOFTWARE IS SUBJECT TO THE FOLLOWING TERMS.
  _##  Permission to use, copy, modify, distribute and/or sell this software 
  _##  and/or its documentation is hereby granted without fee. User agrees 
  _##  to display the above copyright notice and this license notice in all 
  _##  copies of the software and any documentation of the software. User 
  _##  agrees to assume all liability for the use of the software; 
  _##  Hewlett-Packard, Frank Fock, and Jochen Katz make no representations 
  _##  about the suitability of this software for any purpose. It is provided 
  _##  "AS-IS" without warranty of any kind, either express or implied. User 
  _##  hereby grants a royalty-free license to any and all derivatives based
  _##  upon this software code base. 
  _##  
  _##########################################################################*/
/*===================================================================
      U X S N M P . C P P

      UXSNMP CLASS DECLARATION

      Description:    Snmp class

      Author:         Peter E Mellquist
=====================================================================*/

/* CK Ng    added support for WIN32 in the whole file */

#define _INCLUDE_SNMP_ERR_STRINGS

#include <libsnmp.h>

//-----[ includes ]----------------------------------------------------

#if defined (CPU) && CPU == PPC603
#include <sockLib.h>
#include <taskLib.h>
#endif

//----[ snmp++ includes ]----------------------------------------------
#include "snmp_pp/config_snmp_pp.h"
#include "snmp_pp/uxsnmp.h"        // class def for this module
#include "snmp_pp/oid_def.h"       // class def for well known trap oids
#include "snmp_pp/v3.h"
#include "snmp_pp/msgqueue.h"      // message queue
#include "snmp_pp/notifyqueue.h"   // notification queue
#include "snmp_pp/snmpmsg.h"       // asn serialization class
#include "snmp_pp/eventlistholder.h"
#include "snmp_pp/usm_v3.h"
#include "snmp_pp/udp_transport_mapping.h"
#include "snmp_pp/tcp_transport_mapping.h"
#include "snmp_pp/vb.h"
#include "snmp_pp/log.h"
#include "snmp_pp/IPv6Utility.h"

#ifndef WIN32
#include <fcntl.h>
#endif

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {

#endif

static const char *loggerModuleName = "snmp++.uxsnmp";

//-----[ special includes ]-------------------------------------------
extern "C" {
//------------[ if using Wind-U, then bring in the ms-windows header ]
#ifndef WIN32
typedef short WORD;
typedef long DWORD;
#endif
}

//-----[ macros ]------------------------------------------------------
#define DEFAULT_TIMEOUT 1000  // one second default timeout
#define DEFAULT_RETRIES 1     // no retry default

#ifdef WIN32
#ifdef __BCPLUSPLUS__
#define _timeb timeb
#define _ftime ftime
#endif
#define close closesocket
#endif

//--------[ globals ]---------------------------------------------------

//--------------[ well known trap ids ]-----------------------------------
const coldStartOid coldStart;
const warmStartOid warmStart;
const linkDownOid linkDown;
const linkUpOid linkUp;
const authenticationFailureOid authenticationFailure;
const egpNeighborLossOid egpNeighborLoss;
const snmpTrapEnterpriseOid snmpTrapEnterprise;


#ifdef _SNMPv3

void deleteV3Callback(struct Snmp::V3CallBackData *&cbData) {
    if (cbData->pdu) {
        delete cbData->pdu;
        cbData->pdu = 0;
    }
    if (cbData->target) {
        delete cbData->target;
        cbData->target = 0;
    }
    delete cbData;
    cbData = 0;
}

void v3CallBack(int reason, Snmp *snmp, Pdu &pdu, SnmpTarget &target, void *v3cd) {
    struct Snmp::V3CallBackData *cbData = (struct Snmp::V3CallBackData *) v3cd;

    Vb tmpvb;
    pdu.get_vb(tmpvb, 0);

    debugprintf(5, "v3CallBack: received oid: %s with value: %s",
                tmpvb.get_printable_oid(), tmpvb.get_printable_value());
    debugprintf(5, "v3CallBack: error_msg (%s), pdu_type (%i)",
                snmp->error_msg(tmpvb.get_oid()), pdu.get_type());

    if ((pdu.get_type() == REPORT_MSG) &&
        (((tmpvb.get_oid() == oidUsmStatsUnknownEngineIDs) &&
          (cbData->reports_received == 0)) ||
         ((tmpvb.get_oid() == oidUsmStatsNotInTimeWindows) &&
          (cbData->reports_received <= 1)))) {
        // hide those reports from user
        int rc;
        if ((cbData->pdu) && (cbData->target)) {
            rc = snmp->snmp_engine(*(cbData->pdu), cbData->non_reps,
                                   cbData->max_reps, *(cbData->target),
                                   (snmp_callback)(cbData->oldCallback),
                                   (void *) cbData->cbd, INVALID_SOCKET,
                                   cbData->reports_received + 1);
            debugprintf(3, "v3CallBack: snmp_engine called, rc (%i)", rc);
        } else
            rc = SNMP_CLASS_ERROR;

        if (rc != SNMP_CLASS_SUCCESS) {
            // call callback if snmp_engine failed or pdu or target was 0
            debugprintf(3, "v3CallBack: calling user callback");
            snmp_callback tmp_callBack;
            tmp_callBack = (snmp_callback)(cbData->oldCallback);
            tmp_callBack(rc, snmp, pdu, target, (void *) cbData->cbd);
        }
    } else {
        debugprintf(3, "v3CallBack: calling user callback");
        snmp_callback tmp_callBack;
        tmp_callBack = (snmp_callback)(cbData->oldCallback);
        tmp_callBack(reason, snmp, pdu, target, (void *) cbData->cbd);
    }
    // save to delete it here, because either snmp_engine created a new
    // callback entry or the user specified callback has been called
    deleteV3Callback(cbData);
    return;
}
#endif

bool setCloseOnExecFlag(SnmpSocket fd) {
#ifdef WIN32
    return true; // Not implemented for WIN32
#else
    // set FD_CLOEXEC to prevent inheriting the file
    // descriptor of the socket to the child processes
    int flags = fcntl(fd, F_GETFD, 0);
    if (flags < 0) {
        LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
        LOG("Snmp: Could not get flags of socket (errno)");
        LOG(errno);
        LOG_END;

        return false;
    }
    flags |= FD_CLOEXEC;
    flags = fcntl(fd, F_SETFD, flags);
    if (flags < 0) {
        LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
        LOG("Snmp: Could not set CloseOnExec flag for socket (errno)");
        LOG(errno);
        LOG_END;

        return false;
    }
    return true;
#endif
}

//--------[ seed for the first request id of a session ]-----------------
// Request ids correlate a response with its request, so a peer that can
// predict them can answer on behalf of a polled device. Do not use rand()
// without seeding it: it would hand every process of a given build the
// same first request id, and MyMakeReqId() only increments from there.
static unsigned long random_request_id_seed() {
#ifdef HAVE_ARC4RANDOM
    return (unsigned long) arc4random();
#else
    static bool seeded = false;
    if (!seeded) {
        unsigned int seed = (unsigned int) time(0);
#ifndef WIN32
        seed ^= (unsigned int) getpid() << 16;
#endif
        srand(seed);
        seeded = true;
    }
    return (unsigned long) rand();
#endif
}

//--------[ make the pdu request id ]-----------------------------------
// return a unique rid, clock can be too slow , so use current_rid
long Snmp::MyMakeReqId() {
    long rid;
    eventListHolder->snmpEventList()->lock();
    do {
        rid = ++current_rid;

#ifdef INVALID_REQID
        debugprintf(-10, "\nWARNING: Using constant RequestID!\n");
        rid = 0xc0de;
#endif

        if (current_rid > PDU_MAX_RID) {
            current_rid = rid = PDU_MIN_RID;
            // let other tasks proceed
            eventListHolder->snmpEventList()->unlock();
            struct timeval tv;
            tv.tv_sec = 0;
            tv.tv_usec = 100;
            select(0, 0, 0, 0, &tv);
            eventListHolder->snmpEventList()->lock();
        }
    } while (eventListHolder->snmpEventList()->GetEntry(rid));
    eventListHolder->snmpEventList()->unlock();

    return rid;
}

//---------[ Send SNMP Request ]---------------------------------------
// Send out a snmp request
DLLOPT int send_snmp_request(SnmpSocket sock, unsigned char *send_buf,
                             size_t send_len, const Address &address,
                             Snmp *snmp_session) {
    if (snmp_session) {
        return snmp_session->send_raw_data(send_buf, send_len, (Address &) address, sock);
    }

    // Fallback for cases where snmp_session is not provided (legacy or internal)
    // UX only supports UDP type addresses (addr and port) right now
    if ((address.get_type() != Address::type_udp) &&
        (address.get_type() != Address::type_tcp))
        return SNMP_CLASS_TL_UNSUPPORTED; // unsupported address type

    debugprintf(1, "++ SNMP++: sending to %s:", address.get_printable());
    debughexprintf(5, send_buf, SAFE_UINT_CAST(send_len));

    int send_result;

    if (((UdpAddress &) address).get_ip_version() == Address::version_ipv4) {
        // prepare the destination address
        struct sockaddr_in agent_addr; // send socket struct
        memset(&agent_addr, 0, sizeof(agent_addr));
        agent_addr.sin_family = AF_INET;
        agent_addr.sin_addr.s_addr
                = inet_addr(((IpAddress &) address).IpAddress::get_printable());
        agent_addr.sin_port = htons(((UdpAddress &) address).get_port());

        send_result = sendto(sock, (char *) send_buf, SAFE_INT_CAST(send_len), 0,
                             (struct sockaddr *) &agent_addr, sizeof(agent_addr));
    } else {
#ifdef SNMP_PP_IPv6
        struct sockaddr_in6 agent_addr;
        memset(&agent_addr, 0, sizeof(agent_addr));
        unsigned int scope = 0;

        OctetStr addrstr = ((IpAddress &) address).IpAddress::get_printable();

        if (((IpAddress &) address).has_ipv6_scope()) {
            scope = ((IpAddress &) address).get_scope();

            int i = addrstr.len() - 1;
            while ((i > 0) && (addrstr[i] != '%')) {
                addrstr.set_len(addrstr.len() - 1);
                i--;
            }
            if (addrstr[i] == '%')
                addrstr.set_len(addrstr.len() - 1);
        }

        if (inet_pton(AF_INET6, addrstr.get_printable(),
                      &agent_addr.sin6_addr) < 0) {
            LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
            LOG("Snmp transport: inet_pton returns (errno) (str)");
            LOG(errno);
            LOG(strerror(errno));
            LOG_END;
            return -1;
        }
        agent_addr.sin6_family = AF_INET6;
        agent_addr.sin6_port = htons(((UdpAddress &) address).get_port());
        agent_addr.sin6_scope_id = scope;
        send_result = sendto(sock, (char *) send_buf, send_len, 0,
                             (struct sockaddr *) &agent_addr, sizeof(agent_addr));
#else
        debugprintf(0, "User error: Enable IPv6 and recompile snmp++.");
        return -1;
#endif
    }

    if (send_result < 0) {
        debugprintf(0, "Error sending packet: %s", strerror(errno));
        return -1; // send error!
    }

    return 0;
}

//---------[ receive a snmp response ]---------------------------------
// Receive a response from the specified socket.
// This function does not set the request id in the pdu if
// any error occur in receiving or parsing.  This is important
// because the caller initializes this to zero and checks it to
// see whether it has been changed to a valid value.  The
// return value is the normal PDU status or SNMP_CLASS_SUCCESS.
// when we are successful in receiving a pdu.  Otherwise it
// is an error status.

int receive_snmp_response(SnmpSocket sock, Snmp &snmp_session,
                          Pdu &pdu, Address &fromaddress,
                          OctetStr &engine_id,
                          snmp_version &version, OctetStr &community_name,
                          bool process_msg = true) {
    TransportMapping *tm = NULL;
    const std::vector<TransportMapping *> &mappings = snmp_session.get_transport_mappings();
    for (size_t i = 0; i < mappings.size(); i++) {
        if (mappings[i]->get_socket() == sock) {
            tm = mappings[i];
            break;
        }
    }

    if (!tm) return SNMP_CLASS_TL_FAILED;

    unsigned char receive_buffer[MAX_SNMP_PACKET + 1];
    unsigned int receive_buffer_len = 0;

    // Per-message transport-layer security context. Non-secure
    // transports leave transport_security_valid==false.
    TransportStateReference tm_state_ref;
    int status = tm->recv(fromaddress, receive_buffer, receive_buffer_len,
                          MAX_SNMP_PACKET + 1, &tm_state_ref);
    if (status != SNMP_CLASS_SUCCESS)
        return status;

    if (receive_buffer_len > MAX_SNMP_PACKET) {
        LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
        LOG("Snmp: Received message is ignored (packet too long)");
        LOG_END;

        return SNMP_CLASS_ERROR;
    }

    debugprintf(1, "++ SNMP++: data received from %s.",
                fromaddress.get_printable());
    debughexprintf(5, receive_buffer, receive_buffer_len);

    if (process_msg == false)
        return SNMP_CLASS_SUCCESS; // return success

    SnmpMessage snmpmsg;
    if (snmpmsg.load(receive_buffer, receive_buffer_len) != SNMP_CLASS_SUCCESS)
        return SNMP_CLASS_ERROR;

    community_name.clear();
    OctetStr security_name;

#ifdef _SNMPv3
    long int security_model;
    if (snmpmsg.is_v3_message()) {
        int returncode = snmpmsg.unloadv3(pdu, version, engine_id,
                                          security_name, security_model,
                                          fromaddress, snmp_session,
                                          &tm_state_ref);
        if (returncode != SNMP_CLASS_SUCCESS)
            return returncode;
    } else {
#endif
    int returncode = snmpmsg.unload(pdu, community_name, version);
    if (returncode != SNMP_CLASS_SUCCESS)
        return SNMP_CLASS_ERROR;
#ifdef _SNMPv3
  }
    if (version == version3) {
        debugprintf(4, "receive_snmp_response: engine_id (%s), security_name (%s), "
                    "security_model (%i), security_level (%i)",
                    engine_id.get_printable(), security_name.get_printable(),
                    security_model, pdu.get_security_level());
        debugprintf(5, " addtoengineidtable: (%s)",
                    (unsigned char *) fromaddress.get_printable());
    }
#endif

    //-----[ check for error status stuff..]
    // an error status is a valid pdu,
    // the caller needs to know about it
    if (pdu.get_error_status() != 0)
        return pdu.get_error_status();

    debugprintf(5, "receive_snmp_response requestID = %li, "
                "returning SUCCESS.", pdu.get_request_id());

    return SNMP_CLASS_SUCCESS; // Success! return
}

// Convenience overload for callers that do not correlate the received
// message with an outstanding request and therefore do not need the
// version and community of the message.
int receive_snmp_response(SnmpSocket sock, Snmp &snmp_session,
                          Pdu &pdu, Address &fromaddress,
                          OctetStr &engine_id, bool process_msg) {
    snmp_version version = version1;
    OctetStr community_name;

    return receive_snmp_response(sock, snmp_session, pdu, fromaddress,
                                 engine_id, version, community_name,
                                 process_msg);
}


//---------[ receive a snmp trap ]---------------------------------
// Receive a trap from the specified socket
// note: caller has to delete target!
int receive_snmp_notification(SnmpSocket sock, Snmp &snmp_session,
                              Pdu &pdu, SnmpTarget **target) {
    TransportMapping *tm = NULL;
    const std::vector<TransportMapping *> &mappings = snmp_session.get_transport_mappings();
    for (size_t i = 0; i < mappings.size(); i++) {
        if (mappings[i]->get_socket() == sock) {
            tm = mappings[i];
            break;
        }
    }

    if (!tm) return SNMP_CLASS_TL_FAILED;

    unsigned char receive_buffer[MAX_SNMP_PACKET + 1];
    unsigned int receive_buffer_len = 0;
    UdpAddress fromaddress; // Placeholder for now

    TransportStateReference tm_state_ref;
    int status = tm->recv(fromaddress, receive_buffer, receive_buffer_len,
                          MAX_SNMP_PACKET + 1, &tm_state_ref);
    if (status != SNMP_CLASS_SUCCESS)
        return status;

    if (receive_buffer_len > MAX_SNMP_PACKET) {
        // Message is too long...
        debugprintf(1, "Received message is ignored (packet too long)");
        return SNMP_CLASS_ERROR;
    }

    debugprintf(1, "++ SNMP++: data received from %s.",
                fromaddress.get_printable());
    debughexprintf(5, receive_buffer, receive_buffer_len);

    SnmpMessage snmpmsg;
    if (snmpmsg.load(receive_buffer, receive_buffer_len) != SNMP_CLASS_SUCCESS)
        return SNMP_CLASS_ERROR;

    OctetStr community_name;
    snmp_version version;
    OctetStr engine_id;
    OctetStr security_name;

#ifdef _SNMPv3
    long int security_model = SecurityModel_any;
    if (snmpmsg.is_v3_message()) {
        int returncode = snmpmsg.unloadv3(pdu, version, engine_id,
                                          security_name, security_model,
                                          fromaddress, snmp_session,
                                          &tm_state_ref);
        if (returncode != SNMP_CLASS_SUCCESS)
            return returncode;
    } else {
#endif
    int returncode = snmpmsg.unload(pdu, community_name, version);
    if (returncode != SNMP_CLASS_SUCCESS)
        return SNMP_CLASS_ERROR;
#ifdef _SNMPv3
  }

    if (version == version3) {
        *target = new UTarget();
        (*target)->set_address(fromaddress);
        (*target)->set_version(version);
        ((UTarget *) *target)->set_engine_id(engine_id);
        ((UTarget *) *target)->set_security_name(security_name);
        ((UTarget *) *target)->set_security_model(security_model);

        // We should receive traps and informs only, but to be sure that
        // discovery is also working here, we add the engine IDs to the cache
        // though. A noAuthNoPriv REPORT or RESPONSE proves nothing about who
        // sent it, so such an engine id may only fill an empty slot and must
        // not displace what is already known about an engine.
        if (pdu.get_type() == sNMP_PDU_REPORT ||
            pdu.get_type() == sNMP_PDU_RESPONSE) {
            snmp_session.get_mpv3()->add_to_engine_id_table(engine_id,
                                                            (char *) (fromaddress.IpAddress::get_printable()),
                                                            fromaddress.get_port(),
                                                            /*unauthenticated=*/
                                                            pdu.get_security_level() <=
                                                            SNMP_SECURITY_LEVEL_NOAUTH_NOPRIV);
        }
        debugprintf(4, "receive_snmp_notification: engine_id (%s), security_name "
                    "(%s), security_model (%i), security_level (%i)",
                    engine_id.get_printable(), security_name.get_printable(),
                    security_model, pdu.get_security_level());
    } else {
#endif
    *target = new CTarget();
    (*target)->set_version(version);
    (*target)->set_address(fromaddress);
    ((CTarget *) *target)->set_readcommunity(community_name);
    ((CTarget *) *target)->set_writecommunity(community_name);
#ifdef _SNMPv3
  }
#endif
    return SNMP_CLASS_SUCCESS; // Success! return
}


//--------[ map action ]------------------------------------------------
// map the snmp++ action to a SMI pdu type
void Snmp::map_action(unsigned short action, unsigned short &pdu_action) {
    switch (action) {
        case sNMP_PDU_GET:
        case sNMP_PDU_GET_ASYNC:
            pdu_action = sNMP_PDU_GET;
            break;

        case sNMP_PDU_SET:
        case sNMP_PDU_SET_ASYNC:
            pdu_action = sNMP_PDU_SET;
            break;

        case sNMP_PDU_GETNEXT:
        case sNMP_PDU_GETNEXT_ASYNC:
            pdu_action = sNMP_PDU_GETNEXT;
            break;

        case sNMP_PDU_GETBULK:
        case sNMP_PDU_GETBULK_ASYNC:
            pdu_action = sNMP_PDU_GETBULK;
            break;

        case sNMP_PDU_RESPONSE:
            pdu_action = sNMP_PDU_RESPONSE;
            break;

        case sNMP_PDU_INFORM:
        case sNMP_PDU_INFORM_ASYNC:
            pdu_action = sNMP_PDU_INFORM;
            break;

        case sNMP_PDU_REPORT:
            pdu_action = sNMP_PDU_REPORT;
            break;

        default:
            pdu_action = sNMP_PDU_GET; // TM ?? error ??
            break;
    }
}

void Snmp::map_action_to_async(unsigned short pdu_action, unsigned short &action) {
    switch (pdu_action) {
        case sNMP_PDU_GET:
        case sNMP_PDU_GET_ASYNC:
            action = sNMP_PDU_GET_ASYNC;
            break;

        case sNMP_PDU_SET:
        case sNMP_PDU_SET_ASYNC:
            action = sNMP_PDU_SET_ASYNC;
            break;

        case sNMP_PDU_GETNEXT:
        case sNMP_PDU_GETNEXT_ASYNC:
            action = sNMP_PDU_GETNEXT_ASYNC;
            break;

        case sNMP_PDU_GETBULK:
        case sNMP_PDU_GETBULK_ASYNC:
            action = sNMP_PDU_GETBULK_ASYNC;
            break;

        case sNMP_PDU_RESPONSE:
            action = sNMP_PDU_RESPONSE;
            break;

        case sNMP_PDU_INFORM:
        case sNMP_PDU_INFORM_ASYNC:
            action = sNMP_PDU_INFORM_ASYNC;
            break;

        case sNMP_PDU_REPORT:
            action = sNMP_PDU_REPORT;
            break;

        default:
            action = sNMP_PDU_GET_ASYNC; // TM ?? error ??
            break;
    }
}


//------[ Snmp Class Constructor ]--------------------------------------

Snmp::Snmp(int &status, const unsigned short port, const bool bind_ipv6)
    : SnmpSynchronized(),
#ifdef _SNMPv3
      mpv3(v3MP::I),
#endif
      m_isThreadRunning(false), m_pollTimeOut(DEFAULT_TIMEOUT) {
    IpAddress *addresses[2];

    if (bind_ipv6) {
        listen_address = "::";

        addresses[0] = NULL;
        addresses[1] = &listen_address;

        init(status, addresses, 0, port);
    } else {
        listen_address = "0.0.0.0";

        addresses[0] = &listen_address;
        addresses[1] = NULL;

        init(status, addresses, port, 0);
    }
}

Snmp::Snmp(int &status, const UdpAddress &addr)
    : SnmpSynchronized(),
#ifdef _SNMPv3
      mpv3(v3MP::I),
#endif
      m_isThreadRunning(false), m_pollTimeOut(DEFAULT_TIMEOUT) {
    IpAddress *addresses[2];

    listen_address = addr;

    if (listen_address.get_ip_version() == Address::version_ipv4) {
        addresses[0] = &listen_address;
        addresses[1] = NULL;
        init(status, addresses, addr.get_port(), 0);
    } else {
        addresses[0] = NULL;
        addresses[1] = &listen_address;
        init(status, addresses, 0, addr.get_port());
    }
}

Snmp::Snmp(int &status, const UdpAddress &addr_v4,
           const UdpAddress &addr_v6)
    : SnmpSynchronized(),
#ifdef _SNMPv3
      mpv3(v3MP::I),
#endif
      m_isThreadRunning(false), m_pollTimeOut(DEFAULT_TIMEOUT) {
    IpAddress *addresses[2];

    listen_address = addr_v4;
    IpAddress address_v6((IpAddress) addr_v6);
    addresses[0] = &listen_address;
    addresses[1] = &address_v6;

    init(status, addresses, addr_v4.get_port(), addr_v6.get_port());
}

void Snmp::socket_startup() {
#ifdef WIN32
    WSADATA WSAData;
    (void) WSAStartup(0x0101, &WSAData);
#endif
}

void Snmp::socket_cleanup() {
#ifdef WIN32
    int iRetValue = WSACleanup();
    debugprintf(4, "WSACleanup: ReturnValue (%i)", iRetValue);
#endif
}

void Snmp::init(int &status, IpAddress *addresses[2],
                const unsigned short port_v4,
                const unsigned short port_v6) {
#ifdef _THREADS
#ifdef WIN32
    m_hThread = INVALID_HANDLE_VALUE;
#endif
#endif

    eventListHolder = new EventListHolder(this);
    // initialize the request_id
    eventListHolder->snmpEventList()->lock();
    current_rid = (random_request_id_seed()
                   % (PDU_MAX_RID - PDU_MIN_RID + 1)) + PDU_MIN_RID;
    debugprintf(4, "Initialized request_id to %i.", current_rid);
    eventListHolder->snmpEventList()->unlock();

    // initialize all the trap receiving member variables
    notifycallback = 0;
    notifycallback_data = 0;
#ifdef HPUX
    int errno = 0;
#endif

    status = SNMP_CLASS_ERROR;
    iv_snmp_session = INVALID_SOCKET;
#ifdef SNMP_PP_IPv6
    iv_snmp_session_ipv6 = INVALID_SOCKET;
#endif

    /* Open IPv4 socket */
    if (addresses[0]) {
        // open a socket to be used for the session
        if ((iv_snmp_session = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET) {
#ifdef WIN32
            int werr = WSAGetLastError();
            debugprintf(1, "Call to socket throws error %d", werr);
            if (EMFILE == werr || WSAENOBUFS == werr || ENFILE == werr)
                status = SNMP_CLASS_RESOURCE_UNAVAIL;
            else if (WSAEHOSTDOWN == werr)
                status = SNMP_CLASS_TL_FAILED;
            else
                status = SNMP_CLASS_TL_UNSUPPORTED;
#else
            if (EMFILE == errno || ENOBUFS == errno || ENFILE == errno)
                status = SNMP_CLASS_RESOURCE_UNAVAIL;
            else if (EHOSTDOWN == errno)
                status = SNMP_CLASS_TL_FAILED;
            else
                status = SNMP_CLASS_TL_UNSUPPORTED;
#endif
        } else {
            // set up the manager socket attributes
            unsigned long inaddr = inet_addr(addresses[0]->get_printable());
            struct sockaddr_in mgr_addr;
            memset(&mgr_addr, 0, sizeof(mgr_addr));
            mgr_addr.sin_family = AF_INET;
            mgr_addr.sin_addr.s_addr = inaddr;
            mgr_addr.sin_port = htons(port_v4);
#ifdef CYGPKG_NET_OPENBSD_STACK
            mgr_addr.sin_len = sizeof(mgr_addr);
#endif

            setCloseOnExecFlag(iv_snmp_session);

            // bind the socket
            if (bind(iv_snmp_session, (struct sockaddr *) &mgr_addr,
                     sizeof(mgr_addr)) < 0) {
#ifdef WIN32
                int werr = WSAGetLastError();
                debugprintf(1, "Call to bind throws error %d", werr);
                if (WSAEADDRINUSE == werr)
                    status = SNMP_CLASS_TL_IN_USE;
                else if (WSAENOBUFS == werr)
                    status = SNMP_CLASS_RESOURCE_UNAVAIL;
                else if (werr == WSAEAFNOSUPPORT)
                    status = SNMP_CLASS_TL_UNSUPPORTED;
                else if (werr == WSAENETUNREACH)
                    status = SNMP_CLASS_TL_FAILED;
                else if (werr == EACCES)
                    status = SNMP_CLASS_TL_ACCESS_DENIED;
                else
                    status = SNMP_CLASS_INTERNAL_ERROR;
#else
                if (EADDRINUSE == errno)
                    status = SNMP_CLASS_TL_IN_USE;
                else if (ENOBUFS == errno)
                    status = SNMP_CLASS_RESOURCE_UNAVAIL;
                else if (errno == EAFNOSUPPORT)
                    status = SNMP_CLASS_TL_UNSUPPORTED;
                else if (errno == ENETUNREACH)
                    status = SNMP_CLASS_TL_FAILED;
                else if (errno == EACCES)
                    status = SNMP_CLASS_TL_ACCESS_DENIED;
                else {
                    debugprintf(0, "Uncatched errno value %d, returning internal error.",
                                errno);
                    status = SNMP_CLASS_INTERNAL_ERROR;
                }
#endif
                close(iv_snmp_session); // close the dynamic socket
                iv_snmp_session = INVALID_SOCKET;
            } else {
                UdpAddress udp_v4(addresses[0]->get_printable());
                udp_v4.set_port(port_v4);
                // Release the legacy bound socket before constructing the
                // UdpTransportMapping, otherwise its bind() would collide on the
                // same port with EADDRINUSE and the mapping would end up with an
                // INVALID_SOCKET while the working legacy fd is discarded.
                if (iv_snmp_session != INVALID_SOCKET) close(iv_snmp_session);
                iv_snmp_session = INVALID_SOCKET;
                UdpTransportMapping *utm = new UdpTransportMapping(udp_v4);
                if (utm->get_socket() == INVALID_SOCKET) {
                    delete utm;
                    status = SNMP_CLASS_TL_FAILED;
                } else {
                    status = SNMP_CLASS_SUCCESS;
                    iv_snmp_session = utm->get_socket();
                    add_transport_mapping(utm);

                    TcpAddress tcp_v4(addresses[0]->get_printable());
                    tcp_v4.set_port(0); // Use 0 to let OS choose local port for TCP
                    TcpTransportMapping *ttm = new TcpTransportMapping(tcp_v4);
                    add_transport_mapping(ttm);
#ifdef SNMP_BROADCAST
                    int enable_broadcast = 1;
                    setsockopt(iv_snmp_session, SOL_SOCKET, SO_BROADCAST,
                               (char *) &enable_broadcast, sizeof(enable_broadcast));
#endif
                }
            }
        }
        if (status != SNMP_CLASS_SUCCESS)
            return;
    }

    /* Open IPv6 socket */
    if (addresses[1]) {
#ifdef SNMP_PP_IPv6
        // open a socket to be used for the session
        if ((iv_snmp_session_ipv6 = socket(AF_INET6, SOCK_DGRAM, 0))
            == INVALID_SOCKET) {
#ifdef WIN32
        int werr = WSAGetLastError();
        if (EMFILE == werr || WSAENOBUFS == werr || ENFILE == werr)
            status = SNMP_CLASS_RESOURCE_UNAVAIL;
        else if (WSAEHOSTDOWN == werr)
            status = SNMP_CLASS_TL_FAILED;
        else
            status = SNMP_CLASS_TL_UNSUPPORTED;
#else
        if (EMFILE == errno || ENOBUFS == errno || ENFILE == errno)
            status = SNMP_CLASS_RESOURCE_UNAVAIL;
        else if (EHOSTDOWN == errno)
            status = SNMP_CLASS_TL_FAILED;
        else
            status = SNMP_CLASS_TL_UNSUPPORTED;
#endif
    }
    else
        {
            setCloseOnExecFlag(iv_snmp_session_ipv6);

            // set up the manager socket attributes
            struct sockaddr_in6 mgr_addr;
            memset(&mgr_addr, 0, sizeof(mgr_addr));
            unsigned int scope = 0;

            OctetStr addrstr = addresses[1]->get_printable();

            if (addresses[1]->has_ipv6_scope()) {
                scope = addresses[1]->get_scope();

                int i = addrstr.len() - 1;
                while ((i > 0) && (addrstr[i] != '%')) {
                    addrstr.set_len(addrstr.len() - 1);
                    i--;
                }
                if (addrstr[i] == '%')
                    addrstr.set_len(addrstr.len() - 1);
            }
            if (inet_pton(AF_INET6, addrstr.get_printable(),
                          &mgr_addr.sin6_addr) < 0) {
                LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
                LOG("Snmp transport: inet_pton returns (errno) (str)");
                LOG(errno);
                LOG(strerror(errno));
                LOG_END;
                status = SNMP_CLASS_INVALID_ADDRESS;
                return;
            }

            mgr_addr.sin6_family = AF_INET6;
            mgr_addr.sin6_port = htons(port_v6);
            mgr_addr.sin6_scope_id = scope;
            // bind the socket
            if (bind(iv_snmp_session_ipv6, (struct sockaddr *) &mgr_addr,
                     sizeof(mgr_addr)) < 0) {
#ifdef WIN32
        int werr = WSAGetLastError();
        if (WSAEADDRINUSE == werr)
            status = SNMP_CLASS_TL_IN_USE;
        else if (WSAENOBUFS == werr)
            status = SNMP_CLASS_RESOURCE_UNAVAIL;
        else if (werr == WSAEAFNOSUPPORT)
            status = SNMP_CLASS_TL_UNSUPPORTED;
        else if (werr == WSAENETUNREACH)
            status = SNMP_CLASS_TL_FAILED;
        else if (werr == EACCES)
            status = SNMP_CLASS_TL_ACCESS_DENIED;
        else
            status = SNMP_CLASS_INTERNAL_ERROR;
#else
        if (EADDRINUSE == errno)
            status = SNMP_CLASS_TL_IN_USE;
        else if (ENOBUFS == errno)
            status = SNMP_CLASS_RESOURCE_UNAVAIL;
        else if (errno == EAFNOSUPPORT)
            status = SNMP_CLASS_TL_UNSUPPORTED;
        else if (errno == ENETUNREACH)
            status = SNMP_CLASS_TL_FAILED;
        else if (errno == EACCES)
            status = SNMP_CLASS_TL_ACCESS_DENIED;
        else
            status = SNMP_CLASS_INTERNAL_ERROR;
#endif
        close(iv_snmp_session_ipv6); // close the dynamic socket
        iv_snmp_session_ipv6 = INVALID_SOCKET;
      }
      else
        {
            UdpAddress udp_v6(addresses[1]->get_printable());
            udp_v6.set_port(port_v6);
            // Release the legacy bound socket before constructing the
            // UdpTransportMapping to avoid a double-bind on the same port
            // (see IPv4 path above).
            if (iv_snmp_session_ipv6 != INVALID_SOCKET) close(iv_snmp_session_ipv6);
            iv_snmp_session_ipv6 = INVALID_SOCKET;
            UdpTransportMapping *utm = new UdpTransportMapping(udp_v6);
            if (utm->get_socket() == INVALID_SOCKET) {
                delete utm;
                status = SNMP_CLASS_TL_FAILED;
            } else {
                status = SNMP_CLASS_SUCCESS;
                iv_snmp_session_ipv6 = utm->get_socket();
                add_transport_mapping(utm);

                TcpAddress tcp_v6(addresses[1]->get_printable());
                tcp_v6.set_port(0); // Use 0 to let OS choose local port for TCP
                TcpTransportMapping *ttm = new TcpTransportMapping(tcp_v6);
                add_transport_mapping(ttm);
#ifdef SNMP_BROADCAST
        int enable_broadcast = 1;
        setsockopt(iv_snmp_session_ipv6, SOL_SOCKET, SO_BROADCAST,
                   (char *) &enable_broadcast, sizeof(enable_broadcast));
#endif
        }
      }
    }
#else
        debugprintf(0, "User error: Enable IPv6 and recompile snmp++.");
#endif // SNMP_PP_IPv6
    }
    return;
}


//---------[ Snmp Class Destructor ]----------------------------------
Snmp::~Snmp() {
    stop_poll_thread();

    // Clean up outstanding events for all known sockets
    if (iv_snmp_session != INVALID_SOCKET) {
        eventListHolder->snmpEventList()->DeleteSocketEntry(iv_snmp_session);
    }

#ifdef SNMP_PP_IPv6
    if (iv_snmp_session_ipv6 != INVALID_SOCKET) {
        eventListHolder->snmpEventList()->DeleteSocketEntry(iv_snmp_session_ipv6);
    }
#endif

    // Delete all transport mappings (they own and close their sockets)
    for (size_t i = 0; i < transport_mappings.size(); i++) {
        delete transport_mappings[i];
    }
    transport_mappings.clear();
    iv_snmp_session = INVALID_SOCKET;
#ifdef SNMP_PP_IPv6
    iv_snmp_session_ipv6 = INVALID_SOCKET;
#endif

    // shut down trap reception if used
    notify_unregister();

    delete eventListHolder;
}

bool Snmp::add_transport_mapping(TransportMapping *tm) {
    if (!tm) return false;
    transport_mappings.push_back(tm);
    return true;
}

// Get the version of the snmp++ library at runtime
// This function MUST stay in the cpp file!
const char *Snmp::get_version() {
    return SNMP_PP_VERSION_STRING;
}

//-------------------[ returns error string ]--------------------------
const char *Snmp::error_msg(const int c) {
#ifdef _SNMPv3
    if (c >= SNMPv3_USM_MIN_ERROR)
        return ((c > SNMPv3_USM_MAX_ERROR) ? pv3Errs[SNMPv3_USM_ERRORCOUNT + 1] : pv3Errs[c - SNMPv3_USM_MIN_ERROR]);
    if (c <= SNMPv3_MP_MAX_ERROR)
        return ((c < SNMPv3_MP_MIN_ERROR) ? nv3Errs[SNMPv3_MP_ERRORCOUNT + 1] : nv3Errs[SNMPv3_MP_MAX_ERROR - c]);
#endif
    return ((c < 0)
                ? ((c < MAX_NEG_ERROR) ? nErrs[-(MAX_NEG_ERROR) + 1] : nErrs[-c])
                : ((c > MAX_POS_ERROR) ? pErrs[MAX_POS_ERROR + 1] : pErrs[c]));
}

#ifdef _SNMPv3
int Snmp::error_code(const Oid &v3Oid) {
    // UsmStats
    if (v3Oid == oidUsmStatsUnsupportedSecLevels)
        return SNMPv3_USM_UNSUPPORTED_SECURITY_LEVEL;

    if (v3Oid == oidUsmStatsNotInTimeWindows)
        return SNMPv3_USM_NOT_IN_TIME_WINDOW;

    if (v3Oid == oidUsmStatsUnknownUserNames)
        return SNMPv3_USM_UNKNOWN_SECURITY_NAME;

    if (v3Oid == oidUsmStatsUnknownEngineIDs)
        return SNMPv3_USM_UNKNOWN_ENGINEID;

    if (v3Oid == oidUsmStatsWrongDigests)
        return SNMPv3_USM_AUTHENTICATION_FAILURE;

    if (v3Oid == oidUsmStatsDecryptionErrors)
        return SNMPv3_USM_DECRYPTION_ERROR;

    // MPDstats
    if (v3Oid == oidSnmpUnknownSecurityModels)
        return SNMPv3_MP_UNSUPPORTED_SECURITY_MODEL;

    if (v3Oid == oidSnmpInvalidMsgs)
        return SNMPv3_MP_INVALID_MESSAGE;

    if (v3Oid == oidSnmpUnknownPDUHandlers)
        return SNMPv3_MP_UNKNOWN_PDU_HANDLERS;

    if (v3Oid == oidSnmpUnavailableContexts)
        return SNMPv3_MP_UNAVAILABLE_CONTEXT;

    if (v3Oid == oidSnmpUnknownContexts)
        return SNMPv3_MP_UNKNOWN_CONTEXT;

    return MAX_POS_ERROR + 1;
}

#endif

//------------------------[ get ]---------------------------------------
int Snmp::get(Pdu &pdu, SnmpTarget &target) {
    pdu.set_type(sNMP_PDU_GET);
    return snmp_engine(pdu, 0, 0, target, NULL, 0);
}

//------------------------[ get async ]----------------------------------
int Snmp::get(Pdu &pdu, SnmpTarget &target,
              const snmp_callback callback,
              const void *callback_data) {
    pdu.set_type(sNMP_PDU_GET_ASYNC);
    return snmp_engine(pdu, 0, 0, target, callback, callback_data);
}

//------------------------[ get next ]-----------------------------------
int Snmp::get_next(Pdu &pdu, SnmpTarget &target) {
    pdu.set_type(sNMP_PDU_GETNEXT);
    return snmp_engine(pdu, 0, 0, target, NULL, 0);
}

//------------------------[ get next async ]-----------------------------
int Snmp::get_next(Pdu &pdu, SnmpTarget &target,
                   const snmp_callback callback,
                   const void *callback_data) {
    pdu.set_type(sNMP_PDU_GETNEXT_ASYNC);
    return snmp_engine(pdu, 0, 0, target, callback, callback_data);
}

//-------------------------[ set ]---------------------------------------
int Snmp::set(Pdu &pdu, SnmpTarget &target) {
    pdu.set_type(sNMP_PDU_SET);
    return snmp_engine(pdu, 0, 0, target, NULL, 0);
}

//------------------------[ set async ]----------------------------------
int Snmp::set(Pdu &pdu, SnmpTarget &target,
              const snmp_callback callback,
              const void *callback_data) {
    pdu.set_type(sNMP_PDU_SET_ASYNC);
    return snmp_engine(pdu, 0, 0, target, callback, callback_data);
}

//-----------------------[ get bulk ]------------------------------------
int Snmp::get_bulk(Pdu &pdu, // pdu to use
                   SnmpTarget &target, // destination target
                   const int non_repeaters, // number of non repeaters
                   const int max_reps) // maximum number of repetitions
{
    pdu.set_type(sNMP_PDU_GETBULK);
    return snmp_engine(pdu, non_repeaters, max_reps, target, NULL, 0);
}

//-----------------------[ get bulk async ]------------------------------
int Snmp::get_bulk(Pdu &pdu, // pdu to use
                   SnmpTarget &target, // destination target
                   const int non_repeaters, // number of non repeaters
                   const int max_reps, // maximum number of repetitions
                   const snmp_callback callback, // callback to use
                   const void *callback_data) // callback data
{
    pdu.set_type(sNMP_PDU_GETBULK_ASYNC);
    return snmp_engine(pdu, non_repeaters, max_reps, target,
                       callback, callback_data);
}

//------------------------[ inform_response ]----------------------------
int Snmp::response(Pdu &pdu, // pdu to use
                   SnmpTarget &target, // response target
                   const SnmpSocket fd) {
    pdu.set_type(sNMP_PDU_RESPONSE);
    return snmp_engine(pdu, 0, 0, target, NULL, 0, fd);
}

int Snmp::send_raw_data(unsigned char *send_buf,
                        size_t send_len, Address &address, SnmpSocket fd) {
    // Find transport mapping matching address type and IP version
    Address::addr_type addr_type = address.get_type();
    Address::version_type ip_version = address.get_ip_version();
    TransportMapping *tm = NULL;

    for (size_t i = 0; i < transport_mappings.size(); i++) {
        if (transport_mappings[i]->get_addr_type() == addr_type &&
            transport_mappings[i]->get_address().get_ip_version() == ip_version) {
            tm = transport_mappings[i];
            break;
        }
    }

    // Fallback: match by address type only
    if (!tm) {
        for (size_t i = 0; i < transport_mappings.size(); i++) {
            if (transport_mappings[i]->get_addr_type() == addr_type) {
                tm = transport_mappings[i];
                break;
            }
        }
    }

    if (!tm) {
        return SNMP_CLASS_TL_UNSUPPORTED;
    }

    // No lock here - callers (snmp_engine, etc.) already hold the lock
    return tm->send(address, send_buf, (unsigned int) send_len);
}

//-----------------------[ cancel ]--------------------------------------
int Snmp::cancel(const unsigned long request_id) {
    eventListHolder->snmpEventList()->lock();
    int status = eventListHolder->snmpEventList()->DeleteEntry(request_id);
    eventListHolder->snmpEventList()->unlock();

    return status;
}


//----------------------[ sending report, V3 only]-----------------------
int Snmp::report(Pdu &pdu, // pdu to send
                 SnmpTarget &target) // destination target
{
    pdu.set_type(sNMP_PDU_REPORT);
    return snmp_engine(pdu, 0, 0, target, NULL, 0);
}

//----------------------[ blocking inform, V2 only]------------------------
int Snmp::inform(Pdu &pdu, // pdu to send
                 SnmpTarget &target) // destination target
{
    if (target.get_version() == version1) {
        LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
        LOG("Snmp: Invalid Operation: Inform not defined for SNMPv1");
        LOG_END;

        return SNMP_CLASS_INVALID_OPERATION;
    }

    pdu.set_type(sNMP_PDU_INFORM);
    check_notify_timestamp(pdu);
    return snmp_engine(pdu, 0, 0, target, NULL, 0);
}

//----------------------[ asynch inform, V2 only]------------------------
int Snmp::inform(Pdu &pdu, // pdu to send
                 SnmpTarget &target, // destination target
                 const snmp_callback callback, // callback function
                 const void *callback_data) // callback data
{
    if (target.get_version() == version1) {
        LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
        LOG("Snmp: Invalid Operation: Inform not defined for SNMPv1");
        LOG_END;

        return SNMP_CLASS_INVALID_OPERATION;
    }

    pdu.set_type(sNMP_PDU_INFORM_ASYNC);
    check_notify_timestamp(pdu);
    return snmp_engine(pdu, 0, 0, target, callback, callback_data);
}


//---------------------[ send a trap ]-----------------------------------
int Snmp::trap(Pdu &pdu, // pdu to send
               const SnmpTarget &target) // destination target
{
    OctetStr my_get_community;
    OctetStr my_set_community;
    GenAddress address;
    unsigned long my_timeout;
    int my_retry;
    unsigned char version;
    int status;

    debugprintf(1, "++ SNMP++, Send a Trap");
    //---------[ make sure pdu is valid ]---------------------------------
    if (!pdu.valid()) {
        debugprintf(0, "-- SNMP++, PDU Object Invalid");
        return SNMP_CLASS_INVALID_PDU;
    }

    //---------[ make sure target is valid ]------------------------------
    if (!target.valid()) {
        debugprintf(0, "-- SNMP++, Target Object Invalid");
        return SNMP_CLASS_INVALID_TARGET;
    }

    CTarget *ctarget = NULL;
    UTarget *utarget = NULL;
    OctetStr security_name;
    int security_model;

    switch (target.get_type()) {
        case SnmpTarget::type_ctarget:
            ctarget = (CTarget *) (&target);
            break;
        case SnmpTarget::type_utarget:
            utarget = (UTarget *) (&target);
            break;
        case SnmpTarget::type_base:
            debugprintf(0, "-- SNMP++, do not use SnmpTarget, use a  CTarget or UTarget");
            return SNMP_CLASS_INVALID_TARGET;
        default:
            // target is not known
            debugprintf(0, "-- SNMP++, type of target is unknown!");
            return SNMP_CLASS_UNSUPPORTED;
    }

    if (ctarget) {
        debugprintf(3, "snmp::trap called with CTarget");
        if (!ctarget->resolve_to_C(my_get_community, my_set_community, address,
                                   my_timeout, my_retry, version)) {
            debugprintf(0, "-- SNMP++, Resolve Fail (CTarget)");
            return SNMP_CLASS_UNSUPPORTED;
        }
#ifdef _SNMPv3
        if (version == version3) {
            debugprintf(0, "-- SNMP++, use UTarget for SNMPv3");
            return SNMP_CLASS_INVALID_TARGET;
        }
#endif
    } else {
        // target is not a CTarget:
        if (utarget) {
            debugprintf(3, "trap called with UTarget");
            if (!utarget->resolve_to_U(security_name, security_model, address,
                                       my_timeout, my_retry, version)) {
                debugprintf(0, "-- SNMP++, Resolve Fail (UTarget)");
                return SNMP_CLASS_UNSUPPORTED;
            }
#ifdef _SNMPv3
            if (version != version3) {
#endif
            my_get_community = security_name;
            if ((security_model != SNMP_SECURITY_MODEL_V1) &&
                (security_model != SNMP_SECURITY_MODEL_V2)) {
                debugprintf(0, "-- SNMP++, Target contains invalid security_model/version combination");
                return SNMP_CLASS_INVALID_TARGET;
            }
#ifdef _SNMPv3
      } // end if (version != version3)
#endif
        } else {
            // target is neither CTarget nor UTarget:
            debugprintf(0, "-- SNMP++, Resolve Fail");
            return SNMP_CLASS_INVALID_TARGET;
        }
    }

    //--------[ determine request id to use ]------------------------------
    pdu.set_request_id(MyMakeReqId());

    //--------[ check timestamp, if null use system time ]-----------------
    check_notify_timestamp(pdu);

    //------[ validate address to use ]-------------------------------------
    if (!address.valid()) {
        debugprintf(0, "-- SNMP++, Bad address");
        return SNMP_CLASS_INVALID_TARGET;
    }

    if ((address.get_type() != Address::type_ip) &&
        (address.get_type() != Address::type_udp)) {
        debugprintf(0, "-- SNMP++, Bad address type");
        return SNMP_CLASS_TL_UNSUPPORTED;
    }

    UdpAddress udp_address(address);
    if (!udp_address.valid()) {
        debugprintf(0, "-- SNMP++, copy address failed");
        return SNMP_CLASS_RESOURCE_UNAVAIL;
    }

    //----------[ choose the target address port ]-----------------------
    if ((address.get_type() == Address::type_ip) || !udp_address.get_port())
        udp_address.set_port(SNMP_PP_DEFAULT_SNMP_TRAP_PORT);

    //----------[ based on the target type, choose v1 or v1 trap type ]-----
    if (version == version1)
        pdu.set_type(sNMP_PDU_V1TRAP);
    else // v2 and v3 use v2TRAP
        pdu.set_type(sNMP_PDU_TRAP);

    SnmpMessage snmpmsg;

#ifdef _SNMPv3
    if (version == version3) {
        OctetStr engine_id = mpv3->get_local_engine_id();
        if (!utarget) {
            debugprintf(0, "-- SNMP++, dont know how to handle SNMPv3 without UTarget!");
            return SNMP_CLASS_INVALID_TARGET;
        }

        // set context_engine_id of pdu, if it is not set
        if (pdu.get_context_engine_id().len() == 0) {
            debugprintf(8, "Setting contextEngineID of Pdu to (%s)",
                        engine_id.get_printable());
            pdu.set_context_engine_id(engine_id);
        }

        debugprintf(4, "Snmp::trap:");
        debugprintf(4, " engineID (%s), securityName (%s)\n securityModel (%i) security_level (%i)",
                    engine_id.get_printable(), security_name.get_printable(),
                    security_model, pdu.get_security_level());
        debugprintf(4, " Addr/Port (%s)", udp_address.get_printable());

        status = snmpmsg.loadv3(mpv3, pdu, engine_id, security_name,
                                security_model, (snmp_version) version);
    } else
#endif
    status = snmpmsg.load(pdu, my_get_community, (snmp_version) version);

    if (status != SNMP_CLASS_SUCCESS) {
        debugprintf(0, "snmp message load error!");
        return status;
    }

    lock();
    //------[ send the trap ]
#ifdef SNMP_PP_IPv6
    if (udp_address.get_ip_version() == Address::version_ipv4) {
        if (iv_snmp_session != INVALID_SOCKET)
            status = send_snmp_request(iv_snmp_session,
                                       snmpmsg.data(), (size_t) snmpmsg.len(),
                                       udp_address, this);
        else {
            udp_address.map_to_ipv6();
            status = send_snmp_request(iv_snmp_session_ipv6,
                                       snmpmsg.data(), (size_t) snmpmsg.len(),
                                       udp_address, this);
        }
    } else
        status = send_snmp_request(iv_snmp_session_ipv6,
                                   snmpmsg.data(), (size_t) snmpmsg.len(),
                                   udp_address, this);
#else
    status = send_snmp_request(iv_snmp_session, snmpmsg.data(),
                               (size_t) snmpmsg.len(), udp_address, this);
#endif

    unlock();
    if (status != 0)
        return SNMP_CLASS_TL_FAILED;

    return SNMP_CLASS_SUCCESS;
}

//----------------[ set notify_timestamp if it is null ]-------------
#if defined (CPU) && CPU == PPC603

struct SCommTimer {
    unsigned long NumMS;
    unsigned long FractMS;
};

extern "C" {
void GetTime(struct SCommTimer *Time);
}
#endif

void Snmp::check_notify_timestamp(Pdu &pdu) {
    // As we don't know, when the application was started,
    // use a continuously increasing notify_timestamp
    TimeTicks timestamp;
    pdu.get_notify_timestamp(timestamp);
    if (timestamp <= 0) {
#ifdef WIN32
        struct _timeb timebuffer;
        _ftime(&timebuffer);
        timebuffer.time -= 1103760000; // knock off 35 years worth of seconds
        timestamp = SAFE_ULONG_CAST((timebuffer.time * 100) +
                                    (timebuffer.millitm / 10));
#elif defined (CPU) && CPU == PPC603
        SCommTimer theTime;

        GetTime(&theTime); // This function must be defined by the application

        timestamp = theTime.NumMS / 10;
#else
#ifdef HAVE_CLOCK_GETTIME
        struct timespec tsp;
        clock_gettime(CLOCK_MONOTONIC, &tsp);
        timestamp = (tsp.tv_sec * 100) + (tsp.tv_nsec / 10000000);
#else
        struct timeval tp;
        gettimeofday(&tp, NULL);
        tp.tv_sec -= 1103760000; // knock off 35 years worth of seconds
        timestamp = (tp.tv_sec * 100) + (tp.tv_usec / 10000);
#endif
#endif

        pdu.set_notify_timestamp(timestamp);
    }
}

//-----------------------[ read the notification filters ]----------------
int Snmp::get_notify_filter(OidCollection &trapids,
                            TargetCollection &targets) {
    CNotifyEvent *e = eventListHolder->notifyEventList()->GetEntry(this);

    if (!e) return SNMP_CLASS_INVALID;

    e->get_filter(trapids, targets);

    return SNMP_CLASS_SUCCESS;
}

// Set the port for listening to traps and informs.
void Snmp::notify_set_listen_port(const int port) {
    eventListHolder->notifyEventList()->set_listen_port(port);
}

// Get the port that is used for listening to traps and informs.
int Snmp::notify_get_listen_port() {
    return eventListHolder->notifyEventList()->get_listen_port();
}

//-----------------------[ register to get traps]-------------------------
int Snmp::notify_register(const OidCollection &trapids,
                          const TargetCollection &targets,
                          const snmp_callback callback,
                          const void *callback_data) {
    // remove any previous filters for this session
    notify_unregister();

    // assign callback and callback data info
    notifycallback = callback;
    notifycallback_data = (void *) callback_data;

    // add to the notify queue
    return eventListHolder->notifyEventList()->AddEntry(this, trapids, targets);
}

//-----------------------[ un-register to get traps]----------------------
int Snmp::notify_unregister() {
    // remove from the notify queue
    eventListHolder->notifyEventList()->DeleteEntry(this);

    // null out callback information
    notifycallback = 0;
    notifycallback_data = 0;

    return SNMP_CLASS_SUCCESS;
}

//---------[ get / set engine ]-----------------------------------------
// The main snmp engine used for all requests
// async requests return out early and don't wait in here for
// the response
int Snmp::snmp_engine(Pdu &pdu, // pdu to use
                      long int non_reps, // # of non repititions
                      long int max_reps, // # of max repititions
                      SnmpTarget &target, // from this target
                      const snmp_callback cb, // callback for async calls
                      const void *cbd, // callback data
                      SnmpSocket fd,
                      int reports_received,
                      CSNMPMessage *snmp_message) {
    // Transport mapping will be selected later, after address resolution
    TransportMapping *tm = NULL;

    unsigned long req_id = 0; // pdu request id
    int status = 0; // status

#ifdef _SNMPv3
    // save original PDU for later reference
    Pdu backupPdu = pdu;

    for (int maxloops = 0; maxloops < 3; maxloops++) {
#endif
    unsigned short pdu_action; // type of pdu to build
    unsigned short action; // type of pdu to build
    unsigned long my_timeout; // target specific timeout
    int my_retry; // target specific retry

    OctetStr my_get_community;
    OctetStr my_set_community;
    GenAddress address;
    unsigned char version;

    //---------[ make sure pdu is valid ]--------------------------
    if (!pdu.valid())
        return SNMP_CLASS_INVALID_PDU;

    //---------[ depending on user action, map the correct pdu action]
    action = pdu.get_type();
    map_action(action, pdu_action);

    //---------[ check for correct mode ]---------------------------
    // if the class was constructed as a blocked model, callback=0
    // and async calls are attempted, an error is returned
    if ((cb == 0) &&
        ((action == sNMP_PDU_GET_ASYNC) ||
         (action == sNMP_PDU_SET_ASYNC) ||
         (action == sNMP_PDU_GETNEXT_ASYNC) ||
         (action == sNMP_PDU_GETBULK_ASYNC) ||
         (action == sNMP_PDU_INFORM_ASYNC))) {
        debugprintf(0, "-- SNMP++, no callback given for async pdu.");
        return SNMP_CLASS_INVALID_CALLBACK;
    }
    //---------[ more mode checking ]--------------------------------
    // if the class was constructed as an async model, callback = something
    // and blocked calls are attempted, an error is returned
    if ((cb != 0) &&
        ((action == sNMP_PDU_GET) ||
         (action == sNMP_PDU_SET) ||
         (action == sNMP_PDU_GETNEXT) ||
         (action == sNMP_PDU_GETBULK) ||
         (action == sNMP_PDU_INFORM))) {
        debugprintf(0, "-- SNMP++, callback given for sync pdu.");
        return SNMP_CLASS_INVALID_CALLBACK;
    }

    //---------[ make sure target is valid ]-------------------------
    // make sure that the target is valid
    if (!target.valid())
        return SNMP_CLASS_INVALID_TARGET;

    OctetStr community_string;
    OctetStr security_name;
    int security_model;
    CTarget *ctarget = NULL;
    UTarget *utarget = NULL;

    switch (target.get_type()) {
        case SnmpTarget::type_ctarget:
            ctarget = (CTarget *) (&target);
            break;
        case SnmpTarget::type_utarget:
            utarget = (UTarget *) (&target);
            break;
        case SnmpTarget::type_base:
            debugprintf(0, "-- SNMP++, do not use SnmpTarget, use a  CTarget or UTarget");
            return SNMP_CLASS_INVALID_TARGET;
        default:
            /* target is not known */
            debugprintf(0, "-- SNMP++, type of target is unknown!");
            return SNMP_CLASS_UNSUPPORTED;
    }

    if (ctarget) /* Is is a CTarget? */
    {
        debugprintf(3, "snmp_engine called with CTarget");
        if (!ctarget->resolve_to_C(my_get_community, my_set_community,
                                   address, my_timeout, my_retry, version)) {
            debugprintf(0, "-- SNMP++, Resolve Fail (CTarget)");
            return SNMP_CLASS_UNSUPPORTED;
        }
#ifdef _SNMPv3
        if ((version == version3) ||
            (action == sNMP_PDU_REPORT)) {
            debugprintf(0, "-- SNMP++, use UTarget for SNMPv3");
            return SNMP_CLASS_INVALID_TARGET;
        }
#endif
        //----------[ use the appropriate community string ]-----------------
        if ((action == sNMP_PDU_GET) ||
            (action == sNMP_PDU_GET_ASYNC) ||
            (action == sNMP_PDU_GETNEXT) ||
            (action == sNMP_PDU_GETNEXT_ASYNC) ||
            (action == sNMP_PDU_GETBULK) ||
            (action == sNMP_PDU_GETBULK_ASYNC) ||
            (action == sNMP_PDU_INFORM) ||
            (action == sNMP_PDU_INFORM_ASYNC) ||
            (action == sNMP_PDU_RESPONSE))
            community_string = my_get_community;
        else /* got to be a set */
            community_string = my_set_community;
    } else if (utarget) /* Is is a UTarget? */
    {
        debugprintf(3, "snmp_engine called with UTarget");
        if (!utarget->resolve_to_U(security_name, security_model,
                                   address, my_timeout,
                                   my_retry, version)) {
            debugprintf(0, "-- SNMP++, Resolve Fail (UTarget)");
            return SNMP_CLASS_UNSUPPORTED;
        }
#ifdef _SNMPv3
        if (version != version3) {
#endif
        community_string = security_name;
        if (((version == version1) && (security_model != SNMP_SECURITY_MODEL_V1)) ||
            ((version == version2c) && (security_model != SNMP_SECURITY_MODEL_V2))) {
            LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
            LOG("Snmp: Target does not match SNMP version: (security model) (version)");
            LOG(security_model);
            LOG(version);
            LOG_END;

            return SNMP_CLASS_INVALID_TARGET;
        }
#ifdef _SNMPv3
      } // end if (version != version3)
#endif
    } else {
        // target is neither CTarget nor UTarget (should not happen)
        debugprintf(0, "-- SNMP++, Resolve Fail");
        return SNMP_CLASS_INVALID_TARGET;
    }

    if (!address.valid()) {
        debugprintf(0, "-- SNMP++, Target contains invalid address");
        return SNMP_CLASS_INVALID_TARGET;
    }

    //----------[ validate the target address ]--------------------------
    if ((address.get_type() != Address::type_ip) &&
        (address.get_type() != Address::type_udp) &&
        (address.get_type() != Address::type_tcp) &&
        (address.get_type() != Address::type_tls)) {
        debugprintf(0, "-- SNMP++, Bad address type");
        return SNMP_CLASS_TL_UNSUPPORTED;
    }

    if ((address.get_type() == Address::type_tcp) ||
        (address.get_type() == Address::type_tls)) {
        TcpAddress tcp_address(address);
        if (!tcp_address.valid()) {
            debugprintf(0, "-- SNMP++, Bad TCP/TLS address");
            return SNMP_CLASS_RESOURCE_UNAVAIL;
        }
        if (!tcp_address.get_port()) {
            tcp_address.set_port(SNMP_PP_DEFAULT_SNMP_PORT);
            target.set_address(tcp_address);
        }
    } else {
        UdpAddress udp_address(address);
        if (!udp_address.valid()) {
            debugprintf(0, "-- SNMP++, Bad UDP address");
            return SNMP_CLASS_RESOURCE_UNAVAIL;
        }

        //----------[ choose the target address port ]-----------------------
        if ((address.get_type() == Address::type_ip) || !udp_address.get_port()) {
            if (pdu_action == sNMP_PDU_INFORM)
                udp_address.set_port(SNMP_PP_DEFAULT_SNMP_TRAP_PORT);
            else
                udp_address.set_port(SNMP_PP_DEFAULT_SNMP_PORT);

            // We need the port information within the target!
            target.set_address(udp_address);
        }
    }

    const GenAddress &gen_target_address = target.get_address();
    Address &target_address = (Address &) gen_target_address;

    // Find transport mapping matching address type and IP version
    Address::addr_type target_addr_type = target_address.get_type();
    Address::version_type target_ip_version = target_address.get_ip_version();

    for (size_t i = 0; i < transport_mappings.size(); i++) {
        if (transport_mappings[i]->get_addr_type() == target_addr_type &&
            transport_mappings[i]->get_address().get_ip_version() == target_ip_version) {
            tm = transport_mappings[i];
            break;
        }
    }

#ifdef SNMP_PP_IPv6
    // If no matching IP version found, try mapping IPv4 to IPv6
    if (!tm && target_ip_version == Address::version_ipv4) {
        for (size_t i = 0; i < transport_mappings.size(); i++) {
            if (transport_mappings[i]->get_addr_type() == target_addr_type &&
                transport_mappings[i]->get_address().get_ip_version() == Address::version_ipv6) {
                tm = transport_mappings[i];
                if (target_addr_type == Address::type_udp)
                    ((UdpAddress &) target_address).map_to_ipv6();
                else if (target_addr_type == Address::type_tcp)
                    ((TcpAddress &) target_address).map_to_ipv6();
                break;
            }
        }
    }
#endif

    if (!tm) return SNMP_CLASS_TL_UNSUPPORTED;

    // Get socket from transport mapping
    SnmpSocket iv_session_used = fd;
    if (fd == INVALID_SOCKET) {
        iv_session_used = tm->get_socket();
    }

    if ((pdu_action != sNMP_PDU_RESPONSE) &&
        (pdu_action != sNMP_PDU_REPORT)) {
        // set error index to none
        pdu.set_error_index(0);

        // determine request id to use
        if (snmp_message) {
            // Use existing request id in case of resend after timeout
            req_id = snmp_message->GetId();
        } else {
            req_id = MyMakeReqId();
            pdu.set_request_id(req_id);
        }
    }

    //---------[ map GetBulk over v1 to GetNext ]-------------------------
    if ((pdu_action == sNMP_PDU_GETBULK) && ((snmp_version) version == version1))
        pdu_action = sNMP_PDU_GETNEXT;
    if (pdu_action == sNMP_PDU_GETBULK) {
        pdu.set_error_status((int) non_reps);
        pdu.set_error_index((int) max_reps);
    }

    pdu.set_type(pdu_action);
    SnmpMessage snmpmsg;

#ifdef _SNMPv3
    struct V3CallBackData *v3CallBackData = 0;

    if (version == version3) {
        if (!utarget) {
            debugprintf(0, "-- SNMP++, need UTarget to send SNMPv3 message!");
            return SNMP_CLASS_INVALID_TARGET;
        }
        OctetStr engine_id;
        utarget->get_engine_id(engine_id);
        // Look up the actual SecurityModel object so we can decide
        // whether a missing engineID is allowed. USM mandates one (its
        // discovery mechanism fills it in); TSM (RFC 5591) does not have
        // an authoritative engineID and falls back to the RFC 5343
        // localEngineID for contextEngineID.
        SecurityModel *sec_model_for_target = mpv3->get_security_model(security_model);
        const bool model_has_auth_engine_id =
                sec_model_for_target
                    ? sec_model_for_target->has_authoritative_engine_id()
                    : true; // assume USM-style if unknown (preserves legacy behavior)

        if (engine_id.len() == 0) {
            if (mpv3->get_from_engine_id_table(engine_id,
                                               (char *) gen_target_address.cast_ipaddress().get_printable(),
                                               gen_target_address.get_port())
                == SNMPv3_MP_OK) {
                utarget->set_engine_id(engine_id);
            } else if (model_has_auth_engine_id) {
                // check if engine id discovery is enabled
                if ((!mpv3->get_usm()->is_discovery_enabled()) &&
                    ((pdu_action == sNMP_PDU_GET) ||
                     (pdu_action == sNMP_PDU_SET) ||
                     (pdu_action == sNMP_PDU_GETNEXT) ||
                     (pdu_action == sNMP_PDU_GETBULK) ||
                     (pdu_action == sNMP_PDU_INFORM))) {
                    // no engine id, discovery disabled and not authoritative
                    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
                    LOG("Not authoritative and discovery disabled. Target without engine id is invalid");
                    LOG_END;
                    return SNMP_CLASS_INVALID_TARGET;
                }
            }
            // For TSM/other non-authoritative models, engine_id remaining
            // empty is fine — we will use the RFC 5343 localEngineID as
            // contextEngineID below.
        }
        // set context_engine_id of pdu, if it is not set
        if (pdu.get_context_engine_id().len() == 0) {
            if (engine_id.len() > 0) {
                debugprintf(8, "Setting contextEngineID of Pdu to (%s)",
                            engine_id.get_printable());
                pdu.set_context_engine_id(engine_id);
                backupPdu.set_context_engine_id(engine_id);
            } else if (!model_has_auth_engine_id) {
                // RFC 5343 §3.2 step 3: send the request with the well-known
                // localEngineID as contextEngineID; the remote command
                // responder will route it to its default context and reply
                // with its real engineID, which we then cache.
                const OctetStr &local_eid = local_snmp_engine_id();
                debugprintf(8, "Setting contextEngineID of Pdu to localEngineID "
                            "(RFC 5343)");
                pdu.set_context_engine_id(local_eid);
                backupPdu.set_context_engine_id(local_eid);
            }
        }

        debugprintf(4, "Snmp::snmp_engine: engineID (%s), securityName (%s)"
                    "securityModel (%i) security_level (%i)",
                    engine_id.get_printable(), security_name.get_printable(),
                    security_model, pdu.get_security_level());
        debugprintf(4, " Addr/Port (%s)", target_address.get_printable());

        status = snmpmsg.loadv3(mpv3, pdu, engine_id, security_name,
                                security_model, (snmp_version) version);
    } else
#endif
    status = snmpmsg.load(pdu, community_string, (snmp_version) version);

    if (status != SNMP_CLASS_SUCCESS) {
        debugprintf(0, "snmp message load error!");
        return status;
    }

    // first add the message to the queue
    if ((pdu_action != sNMP_PDU_RESPONSE) &&
        (pdu_action != sNMP_PDU_REPORT)) {
        snmp_callback callback = cb;
        const void *callback_data = cbd;

#ifdef _SNMPv3
        if ((snmp_message == nullptr) && (version == version3) &&
            ((action == sNMP_PDU_GET_ASYNC) ||
             (action == sNMP_PDU_SET_ASYNC) ||
             (action == sNMP_PDU_GETNEXT_ASYNC) ||
             (action == sNMP_PDU_GETBULK_ASYNC) ||
             (action == sNMP_PDU_INFORM_ASYNC))) {
            // add callback for v3
            v3CallBackData = new struct V3CallBackData;

            v3CallBackData->pdu = new Pdu(pdu);
            v3CallBackData->pdu->set_type(backupPdu.get_type());
            v3CallBackData->non_reps = non_reps;
            v3CallBackData->max_reps = max_reps;

            v3CallBackData->target = new UTarget(*utarget);
            v3CallBackData->oldCallback = cb;
            v3CallBackData->cbd = cbd;
            v3CallBackData->reports_received = reports_received;

            callback = v3CallBack;
            callback_data = (void *) v3CallBackData;
        }
#endif
        if (snmp_message == nullptr) {
            // Add the message to the message queue
            eventListHolder->snmpEventList()->AddEntry(req_id, this, iv_session_used,
                                                       target, pdu, snmpmsg.data(), (size_t) snmpmsg.len(),
                                                       target_address, callback, (void *) callback_data);
        } else {
            // Update existing message
            snmp_message->Update(snmpmsg.data(), (size_t) snmpmsg.len());
        }
    }

    //------[ send the request ]
    lock();
    status = send_snmp_request(iv_session_used,
                               snmpmsg.data(), (size_t) snmpmsg.len(),
                               target_address, this);
    unlock();

    if ((status == 0) &&
        (pdu_action != sNMP_PDU_RESPONSE) &&
        (pdu_action != sNMP_PDU_REPORT) &&
        (tm->get_socket() != iv_session_used)) {
        // Stream transports (TLS) open their connection within send(),
        // so the socket the response arrives on is only known now. The
        // event loop has to wait for the response on that socket.
        CSNMPMessageQueue *queue = eventListHolder->snmpEventList();
        queue->lock();
        CSNMPMessage *msg = snmp_message ? snmp_message : queue->GetEntry(req_id);
        if (msg)
            msg->SetSocket(tm->get_socket());
        queue->unlock();
    }

    if (snmp_message != nullptr) {
        // We can return status here
        return status;
    }

    if (status != 0) {
        if ((pdu_action != sNMP_PDU_RESPONSE) &&
            (pdu_action != sNMP_PDU_REPORT)) {
            // remove the id from message queue
            eventListHolder->snmpEventList()->lock();
            eventListHolder->snmpEventList()->DeleteEntry(req_id);
            eventListHolder->snmpEventList()->unlock();

#ifdef _SNMPv3
            // dont forget to delete this
            if (v3CallBackData) deleteV3Callback(v3CallBackData);
#endif
        }
        return SNMP_CLASS_TL_FAILED;
    }

    if ((pdu_action == sNMP_PDU_RESPONSE) ||
        (pdu_action == sNMP_PDU_REPORT))
        return SNMP_CLASS_SUCCESS; // don't wait for an answer

    //----[ if an async mode request then return success ]-----
    if ((action == sNMP_PDU_GET_ASYNC) ||
        (action == sNMP_PDU_SET_ASYNC) ||
        (action == sNMP_PDU_GETNEXT_ASYNC) ||
        (action == sNMP_PDU_GETBULK_ASYNC) ||
        (action == sNMP_PDU_INFORM_ASYNC))
        return SNMP_CLASS_SUCCESS;

    // Now wait for the response (or timeout) for our message.
    // This handles any necessary retries.
    status = eventListHolder->SNMPBlockForResponse(req_id, pdu);

    if (pdu.get_type() != REPORT_MSG) {
#ifdef _SNMPv3
        if (status == SNMPv3_MP_OK)
            return SNMP_CLASS_SUCCESS;
        else
#endif
        return status;
    }
#ifdef _SNMPv3
    else
    if (status == SNMPv3_USM_DECRYPTION_ERROR)
        return status;

    // We received a REPORT-MSG, check if we should try another time
    Vb first_vb;
    Oid first_oid;
    pdu.get_vb(first_vb, 0);
    first_vb.get_oid(first_oid);

    debugprintf(1, "received oid: %s with value: %s",
                first_vb.get_printable_oid(), first_vb.get_printable_value());
    debugprintf(1, "%s", error_msg(first_oid));

    switch (maxloops) {
        case 0: {
            // This was our first try, so we may receive a unknown engine id
            // report or a not in time window report
            if (first_oid == oidUsmStatsUnknownEngineIDs) {
                pdu = backupPdu; // restore pdu and try again
                break;
            } else if (first_oid == oidUsmStatsNotInTimeWindows) {
                ++maxloops; // increase it, as the next request must succeed
                pdu = backupPdu; // restore pdu and try again
                break;
            }
            return (status == SNMPv3_MP_OK) ? SNMP_CLASS_SUCCESS : status;
        }
        case 1: {
            // This was the second try, engine id discovery should be ok
            // so test only for not in time report
            if (first_oid == oidUsmStatsNotInTimeWindows) {
                pdu = backupPdu; // restore pdu and try again
                break;
            }
            return (status == SNMPv3_MP_OK) ? SNMP_CLASS_SUCCESS : status;
        }
        case 2: {
            // We tried three times: one for engine id discovery, one for
            // time sync and we still get a report --> somethings wrong!
            return (status == SNMPv3_MP_OK) ? SNMP_CLASS_SUCCESS : status;
        }
    }
  }
#endif
    return status;
}

#ifdef _SNMPv3
int Snmp::engine_id_discovery(OctetStr &engine_id,
                              const int timeout_sec,
                              const UdpAddress &addr) {
    unsigned char *message;
    int message_length;
    SnmpSocket sock;
    SnmpMessage snmpmsg;

    unsigned char snmpv3_message[60] = {
        0x30, 0x3a,
        0x02, 0x01, 0x03, // Version: 3
        0x30, 0x0f, // global header length 15
        0x02, 0x03, 0x01, 0x00, 0x00, // message id
        0x02, 0x02, 0x10, 0x00, // message max size
        0x04, 0x01, 0x04, // flags (reportable set)
        0x02, 0x01, 0x03, // security model USM
        0x04, 0x10, // security params
        0x30, 0x0e,
        0x04, 0x00, // no engine id
        0x02, 0x01, 0x00, // boots 0
        0x02, 0x01, 0x00, // time 0
        0x04, 0x00, // no user name
        0x04, 0x00, // no auth par
        0x04, 0x00, // no priv par
        0x30, 0x12,
        0x04, 0x00, // no context engine id
        0x04, 0x00, // no context name
        0xa0, 0x0c, // GET PDU
        0x02, 0x02, 0x34, 0x26, // request id
        0x02, 0x01, 0x00, // error status no error
        0x02, 0x01, 0x00, // error index 0
        0x30, 0x00 // no data
    };

    message = (unsigned char *) snmpv3_message;
    message_length = 60;

    engine_id.clear();

    UdpAddress uaddr(addr);

#ifdef SNMP_PP_IPv6
if (uaddr.get_ip_version()== Address::version_ipv4)
  {
    if (iv_snmp_session != INVALID_SOCKET)
      sock = iv_snmp_session;
    else
    {
      uaddr.map_to_ipv6();
      sock = iv_snmp_session_ipv6;
    }
  }
  else
sock= iv_snmp_session_ipv6;
#else
sock= iv_snmp_session;
#endif

lock();
  if (send_snmp_request(sock, message, message_length, uaddr, this) < 0)
  {
    debugprintf(0, "Error sending message.");
    unlock();
    return SNMP_CLASS_TL_FAILED;
  }

// now wait for the responses
int nfound = 0;
msec end_time;
struct timeval fd_timeout;

end_time+= timeout_sec *1000;

  do
  {
    bool something_to_receive = false;
    end_time.GetDeltaFromNow(fd_timeout);

#ifdef HAVE_POLL_SYSCALL
struct pollfd readfds;
memset (&readfds, 0, sizeof(struct pollfd));
readfds.fd= sock;
readfds.events= POLLIN;
int timeout = fd_timeout.tv_sec * 1000 + fd_timeout.tv_usec / 1000;
nfound= poll(&readfds, 1, timeout);
    if ((nfound> 0) && (readfds.revents &POLLIN))
something_to_receive=true;
#else
fd_set readfds;
FD_ZERO (&readfds);
FD_SET(sock, &readfds);

nfound= select((int)(sock+ 1), &readfds, NULL, NULL, &fd_timeout);
    if ((nfound> 0) && (FD_ISSET(sock, &readfds)))
something_to_receive=true;
#endif

if (something_to_receive) {
    // receive message
    UdpAddress from;
    Pdu dummy_pdu;
    int res = receive_snmp_response(sock, *this, dummy_pdu,
                                    (Address &) from, engine_id, true /* process_msg */);
    if ((res == SNMP_CLASS_SUCCESS) ||
        (res == SNMPv3_MP_UNKNOWN_PDU_HANDLERS)) {
        //dummy_pdu.get_context_engine_id(engine_id);
        debugprintf(3, "Response received from (%s) id %s.",
                    from.get_printable(), engine_id.get_printable());
        unlock();
        return SNMP_CLASS_SUCCESS;
    } else {
        debugprintf(0, "Error receiving discovery response.");
    }
}
  } while ((nfound> 0) ||
(fd_timeout.tv_sec> 0) || (fd_timeout.tv_usec> 0));
unlock();

  return SNMP_CLASS_TIMEOUT;
}

// RFC 5343 contextEngineID discovery.
int Snmp::discover_engine_id_5343(UTarget &target, OctetStr &engine_id) {
    engine_id.clear();

    // Build a one-shot GET for snmpEngineID.0.
    Pdu pdu;
    Vb vb;
    vb.set_oid(Oid(oidV3SnmpEngineID));
    pdu += vb;

    // RFC 5343 §3.2 step 3: contextEngineID = localEngineID.
    pdu.set_context_engine_id(local_snmp_engine_id());
    pdu.set_context_name(OctetStr(""));

    // Ensure the target is set up for SNMPv3; the security model has
    // already been chosen by the caller (typically TSM for tls:/dtls:
    // transports, but the procedure works equally with USM if the
    // caller wants to bypass USM's discovery).
    if (target.get_version() != version3)
        target.set_version(version3);

    // Make sure target has no engine_id forced — we want the snmp engine
    // to send with localEngineID via our snmp_engine TSM path.
    OctetStr saved_engine_id;
    target.get_engine_id(saved_engine_id);
    if (saved_engine_id.len() > 0)
        target.set_engine_id(OctetStr(""));

    int status = this->get(pdu, target);

    if (status == SNMP_CLASS_SUCCESS) {
        Vb result_vb;
        if (pdu.get_vb_count() > 0) {
            pdu.get_vb(result_vb, 0);
            result_vb.get_value(engine_id);
        }
        if (engine_id.len() == 0) {
            // The agent answered but the VarBind value was empty / wrong type.
            status = SNMP_CLASS_ERROR;
        } else {
            // Cache for subsequent requests on this target. The engine id is the
            // value of a VarBind of a response to our own request, so it is only
            // trustworthy if that exchange was authenticated - which it is over a
            // secure transport (TSM), but not for a noAuthNoPriv USM exchange.
            target.set_engine_id(engine_id);
            const GenAddress &addr = target.get_address();
            if (mpv3)
                mpv3->add_to_engine_id_table(
                    engine_id,
                    (char *) addr.cast_ipaddress().get_printable(),
                    addr.get_port(),
                    /*unauthenticated=*/
                    pdu.get_security_level() <= SNMP_SECURITY_LEVEL_NOAUTH_NOPRIV);
        }
    } else if (saved_engine_id.len() > 0) {
        // Restore caller-supplied engine_id on failure.
        target.set_engine_id(saved_engine_id);
    }

    return status;
}
#endif

// Send a SNMP Broadcast message.
int Snmp::broadcast_discovery(UdpAddressCollection &addresses,
                              const int timeout_sec,
                              const UdpAddress &addr,
                              const snmp_version version,
                              const OctetStr *community) {
    unsigned char *message;
    int message_length;
    SnmpSocket sock;
    SnmpMessage snmpmsg;

#ifdef _SNMPv3
    unsigned char snmpv3_broadcast_message[60] = {
        0x30, 0x3a,
        0x02, 0x01, 0x03, // Version: 3
        0x30, 0x0f, // global header length 15
        0x02, 0x03, 0x01, 0x00, 0x00, // message id
        0x02, 0x02, 0x10, 0x00, // message max size
        0x04, 0x01, 0x04, // flags (reportable set)
        0x02, 0x01, 0x03, // security model USM
        0x04, 0x10, // security params
        0x30, 0x0e,
        0x04, 0x00, // no engine id
        0x02, 0x01, 0x00, // boots 0
        0x02, 0x01, 0x00, // time 0
        0x04, 0x00, // no user name
        0x04, 0x00, // no auth par
        0x04, 0x00, // no priv par
        0x30, 0x12,
        0x04, 0x00, // no context engine id
        0x04, 0x00, // no context name
        0xa0, 0x0c, // GET PDU
        0x02, 0x02, 0x34, 0x26, // request id
        0x02, 0x01, 0x00, // error status no error
        0x02, 0x01, 0x00, // error index 0
        0x30, 0x00 // no data
    };

    if (version == version3) {
        message = (unsigned char *) snmpv3_broadcast_message;
        message_length = 60;
    } else
#endif
    {
        Pdu pdu;
        Vb vb;
        OctetStr get_community;

        vb.set_oid("1.3.6.1.2.1.1.1.0");
        pdu += vb;
        pdu.set_error_index(0); // set error index to none
        pdu.set_request_id(MyMakeReqId()); // determine request id to use
        pdu.set_type(sNMP_PDU_GET); // set pdu type

        if (community)
            get_community = *community;
        else
            get_community = "public";

        int status = snmpmsg.load(pdu, get_community, version);
        if (status != SNMP_CLASS_SUCCESS) {
            debugprintf(0, "Error encoding broadcast pdu (%i).", status);
            return status;
        }
        message = snmpmsg.data();
        message_length = snmpmsg.len();
    }

    UdpAddress uaddr(addr);

#ifdef SNMP_PP_IPv6
    if (uaddr.get_ip_version() == Address::version_ipv4) {
        if (iv_snmp_session != INVALID_SOCKET)
            sock = iv_snmp_session;
        else {
            uaddr.map_to_ipv6();
            sock = iv_snmp_session_ipv6;
        }
    } else
        sock = iv_snmp_session_ipv6;
#else
    sock = iv_snmp_session;
#endif

    lock();
    if (send_snmp_request(sock, message, message_length, uaddr, this) < 0) {
        debugprintf(0, "Error sending broadast.");
        unlock();
        return SNMP_CLASS_TL_FAILED;
    }

    // now wait for the responses
    int nfound = 0;
    msec end_time;
    struct timeval fd_timeout;

    end_time += timeout_sec * 1000;

    do {
        bool something_to_receive = false;
        end_time.GetDeltaFromNow(fd_timeout);

#ifdef HAVE_POLL_SYSCALL
        struct pollfd readfds;
        memset(&readfds, 0, sizeof(struct pollfd));
        readfds.fd = sock;
        readfds.events = POLLIN;
        int timeout = fd_timeout.tv_sec * 1000 + fd_timeout.tv_usec / 1000;
        nfound = poll(&readfds, 1, timeout);
        if ((nfound > 0) && (readfds.revents & POLLIN))
            something_to_receive = true;
#else
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);

        nfound = select((int) (sock + 1), &readfds, NULL, NULL, &fd_timeout);
        if ((nfound > 0) && (FD_ISSET(sock, &readfds)))
            something_to_receive = true;
#endif

        if (something_to_receive) {
            // receive message
            UdpAddress from;
            OctetStr engine_id;
            Pdu dummy_pdu;
            if (receive_snmp_response(sock, *this, dummy_pdu,
                                      from, engine_id, false /* process_msg */)
                == SNMP_CLASS_SUCCESS) {
                addresses += from;
            } else {
                debugprintf(0, "Error receiving broadcast response.");
            }
        }
    } while ((nfound > 0) ||
             (fd_timeout.tv_sec > 0) || (fd_timeout.tv_usec > 0));
    unlock();

#ifdef __DEBUG
    for (int i = 0; i < addresses.size(); ++i) {
        debugprintf(3, "Broadcast response received from (%s).",
                    addresses[i].get_printable());
    }
#endif
    return 0;
}

//     Starts the working thread for the recovery of the pending events
bool Snmp::start_poll_thread(const int timeout) {
#ifdef _THREADS
    // store the timeout value for later
    m_pollTimeOut = timeout;

    // if we are already running return ok
    if (m_isThreadRunning == true) return true;

    // since we are here, things must be fine so far...
    m_isThreadRunning = true;

    // start the ProcessThread function....
#ifdef WIN32
    DWORD id;
    m_hThread = CreateThread(NULL, 0,
                             (LPTHREAD_START_ROUTINE) & Snmp::process_thread,
                             this, 0, &id);
    if (m_hThread == NULL) {
        debugprintf(0, "Could not create ProcessThread");
        m_isThreadRunning = false;
        m_hThread = INVALID_HANDLE_VALUE;
    }
#elif defined (CPU) && CPU == PPC603
    m_hThread = taskSpawn("Snmp::process_thread", 0, 0, 10000, (int (*)(...)) Snmp::process_thread, (int) this, 0, 0, 0,
                          0, 0, 0, 0, 0, 0);
    if (m_hThread == ERROR) {
        // Could not create thread.
        debugprintf(0, "Could not create ProcessThread");
        m_isThreadRunning = false;
    }
#else
    int rc = pthread_create(&m_hThread, NULL, Snmp::process_thread,
                            (void *) this);
    if (rc) {
        // Could not create thread.
        debugprintf(0, "Could not create ProcessThread");
        m_isThreadRunning = false;
    }
#endif
#endif
    return m_isThreadRunning;
}

///////////////////////////////////////////////////////////////////////////////
//	stop_poll_thread
//     Stops the recovery of the pending events
//
///////////////////////////////////////////////////////////////////////////////
void Snmp::stop_poll_thread() {
    if (m_isThreadRunning == false) return;

#ifdef _THREADS
    // tell the thread to stop
    m_isThreadRunning = false;

    // Wait for the working thread to stop....
#ifdef WIN32
    if (m_hThread != INVALID_HANDLE_VALUE) {
        ::WaitForSingleObject(m_hThread, INFINITE);
        CloseHandle(m_hThread);
        m_hThread = INVALID_HANDLE_VALUE;
    }
#elif defined (CPU) && CPU == PPC603
    while (taskIdVerify(m_hThread) == OK)
        taskDelay(10);
#else
    pthread_join(m_hThread, NULL);
#endif
#endif
}

#ifdef WIN32
int Snmp::process_thread(Snmp *snmp) {

#else
void *Snmp::process_thread(void *arg) {
    Snmp * snmp = (Snmp *) arg;
#endif // !WIN32

    // Loop as long as we haven't stopped
    while (snmp->is_running()) {
        snmp->eventListHolder->SNMPProcessEvents(snmp->m_pollTimeOut);
    }

#ifdef _THREADS
#ifdef WIN32
#else
#if defined (CPU) && CPU == PPC603
    exit(0);
#else
    pthread_exit(0);
#endif
#endif
#endif
    return 0;
}

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif
