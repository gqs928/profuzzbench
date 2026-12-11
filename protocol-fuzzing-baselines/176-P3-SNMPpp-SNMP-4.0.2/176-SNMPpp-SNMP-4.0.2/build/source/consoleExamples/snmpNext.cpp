/*_############################################################################
  _## 
  _##  snmpNext.cpp  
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
/*
  snmpNext.cpp

  Copyright (c) 1996
  Hewlett-Packard Company

  ATTENTION: USE OF THIS SOFTWARE IS SUBJECT TO THE FOLLOWING TERMS.
  Permission to use, copy, modify, distribute and/or sell this software
  and/or its documentation is hereby granted without fee. User agrees
  to display the above copyright notice and this license notice in all
  copies of the software and any documentation of the software. User
  agrees to assume all liability for the use of the software; Hewlett-Packard
  makes no representations about the suitability of this software for any
  purpose. It is provided "AS-IS" without warranty of any kind,either express
  or implied. User hereby grants a royalty-free license to any and all
  derivatives based upon this software code base.

  Peter E. Mellquist
*/

#include <libsnmp.h>

// Pull OpenSSL headers in before snmp++ headers so OPENSSL_VERSION_NUMBER
// is defined when auth_priv.h decides whether to expose the legacy
// provider loader. The provider header is needed for OSSL_PROVIDER which
// auth_priv.h references in its private section on OpenSSL 3.0+.
#include "snmp_pp/config_snmp_pp.h"
#ifdef _USE_OPENSSL
#include <openssl/opensslv.h>
#if OPENSSL_VERSION_NUMBER >= 0x30000000
#include <openssl/provider.h>
#endif
#endif

#include "snmp_pp/snmp_pp.h"
#include "snmp_pp/auth_priv.h"

#if defined(_SNMPv3) && defined(_USE_OPENSSL)
#include "snmp_pp/tls_transport_mapping.h"
#include "snmp_pp/tls_tm_security_callback.h"
#include "snmp_pp/tsm.h"
#include "snmp_pp/mp_v3.h"
#include <openssl/x509.h>
#define HAVE_TLSTM 1
#endif

#include <cstring>
#include <string>

#ifdef WIN32
#define strcasecmp _stricmp
#endif

#ifdef SNMP_PP_NAMESPACE
using namespace Snmp_pp;
#endif

#ifdef HAVE_TLSTM
// Minimal TlsTmSecurityCallback for the example: accepts whatever cert
// the TLS layer presents (path validation against the configured trust
// store has already passed by the time we get here) and maps it to a
// fixed tmSecurityName supplied on the command line.
class CliTlsTmSecurityCallback : public TlsTmSecurityCallback {
public:
    CliTlsTmSecurityCallback(const std::string &sec_name,
                             const std::string &local_alias)
        : security_name(sec_name), local_alias(local_alias) {
    }

    virtual OctetStr get_security_name(STACK_OF(X509) * /*chain*/) { return OctetStr(security_name.c_str()); }
    virtual bool is_client_certificate_accepted(X509 *) { return true; }
    virtual bool is_server_certificate_accepted(STACK_OF(X509) *) { return true; }
    virtual bool is_accepted_issuer(X509 *) { return true; }
    virtual std::string get_local_certificate_alias(const Address &) { return local_alias; }

private:
    std::string security_name;
    std::string local_alias;
};
#endif // HAVE_TLSTM

static void usage() {
    std::cout << "Usage:\n";
    std::cout << "snmpNext [udp:|tcp:|tls:]IpAddress | DNSName [Oid] [options]\n";
    exit(1);
}

static void help() {
    std::cout << "Usage:\n";
    std::cout << "snmpNext [udp:|tcp:|tls:]IpAddress | DNSName [Oid] [options]\n";
    std::cout << "Oid: sysDescr object is default\n";
    std::cout << "options: -vN , use SNMP version 1, 2 or 3, default is 1\n";
    std::cout << "         -PPort , remote port to use\n";
    std::cout << "         -CCommunity_name, specify community default is 'public' \n";
    std::cout << "         -rN , retries default is N = 1 retry\n";
    std::cout << "         -tN , timeout in hundredths of seconds; default is N = 100\n";
#ifdef _SNMPv3
    std::cout << "         -snSecurityName,\n";
    std::cout << "         -slN , securityLevel to use, default N = 3 = authPriv\n";
    std::cout << "         -smN , securityModel to use, 3 = USM (default), 4 = TSM (RFC 5591)\n";
    std::cout << "         -cnContextName, default empty string\n";
    std::cout << "         -ceContextEngineID, as hex e.g. 800007E580, default empty string\n";
    std::cout << "         -authPROT, use authentication protocol NONE, SHA or MD5\n";
    std::cout << "         -privPROT, use privacy protocol NONE, DES, 3DESEDE, IDEA, AES128, AES192 or AES256\n";
    std::cout << "         -uaAuthPassword\n";
    std::cout << "         -upPrivPassword\n";
#endif
#ifdef HAVE_TLSTM
    std::cout << "       TLS options (used with tls: prefix on the target):\n";
    std::cout << "         --tls-version=VER , minimum TLS version (TLSv1.2 default, TLSv1.3)\n";
    std::cout << "         --key-store=FILE , PEM file with the local certificate (+chain)\n";
    std::cout << "         --key=FILE , PEM file with the local private key\n";
    std::cout << "         --key-store-pass=PW , passphrase for an encrypted private key\n";
    std::cout << "         --trust-store=PATH , PEM CA bundle file, or directory of hashed CA certs\n";
    std::cout << "         --trust-store-pass=PW , reserved for PKCS#12 truststores (warns if set)\n";
    std::cout << "         --tls-local-bind=ADDR , local TCP address to bind (default 127.0.0.1:0)\n";
    std::cout << "       When tls: is used, the security model defaults to TSM (4) and the\n";
    std::cout << "       SNMP security name (-sn) is derived from the peer's certificate by\n";
    std::cout << "       the security callback (this example uses the value passed to -sn).\n";
#endif
#ifdef WITH_LOG_PROFILES
    std::cout << "         -Lprofile , log profile to use, default is '"
#ifdef DEFAULT_LOG_PROFILE
            << DEFAULT_LOG_PROFILE
#else
         << "original"
#endif
            << "'\n";
#endif
    std::cout << "         -h, -? - prints this help\n";
    exit(1);
}

int main(int argc, char **argv) {
    //---------[ check the arg count ]----------------------------------------
    if (argc < 2)
        usage();
    if (strstr(argv[1], "-h") != 0)
        help();
    if (strstr(argv[1], "-?") != 0)
        usage();

#if !defined(_NO_LOGGING) && !defined(WITH_LOG_PROFILES)
    // Set filter for logging
    DefaultLog::log()->set_filter(ERROR_LOG, 7);
    DefaultLog::log()->set_filter(WARNING_LOG, 7);
    DefaultLog::log()->set_filter(EVENT_LOG, 7);
    DefaultLog::log()->set_filter(INFO_LOG, 7);
    DefaultLog::log()->set_filter(DEBUG_LOG, 7);
#endif

    Snmp::socket_startup(); // Initialize socket subsystem

    //---------[ make a GenAddress and Oid object to retrieve ]---------------
    // make a SNMP++ Generic address
    GenAddress address(argv[1], Address::type_invalid);
    if (!address.valid()) {
        // check validity of address
        std::cout << "Invalid Address or DNS Name, " << argv[1] << "\n";
        usage();
    }
    Oid oid("1.3.6.1.2.1.1.1"); // default is sysDescr
    int oid_count = 0;
    if (argc >= 3) {
        // if 3 args, then use the callers Oid
        if (strstr(argv[2], "-") == 0) {
            oid = argv[2];
            oid_count++;
            if (!oid.valid()) {
                // check validity of user oid
                std::cout << "Invalid Oid, " << argv[2] << "\n";
                usage();
            }
        }
    }

    //---------[ determine options to use ]-----------------------------------
    snmp_version version = version1; // default is v1
    int retries = 1; // default retries is 1
    int timeout = 100; // default is 1 second
    u_short port = 161; // default snmp port is 161
    bool port_overridden = false; // set by -PNNN
    OctetStr community("public"); // community name

#ifdef _SNMPv3
    OctetStr privPassword("");
    OctetStr authPassword("");
    OctetStr securityName("");
    int securityModel = SNMP_SECURITY_MODEL_USM;
    int securityLevel = SNMP_SECURITY_LEVEL_AUTH_PRIV;
    OctetStr contextName("");
    OctetStr contextEngineID("");
    long authProtocol = SNMP_AUTHPROTOCOL_NONE;
    long privProtocol = SNMP_PRIVPROTOCOL_NONE;
    v3MP *v3_MP;
#endif
#ifdef HAVE_TLSTM
    std::string tls_version = "TLSv1.2";
    std::string tls_key_store; // PEM cert (+ chain)
    std::string tls_key; // PEM private key
    std::string tls_key_store_pass;
    std::string tls_trust_store;
    std::string tls_trust_store_pass;
    std::string tls_local_bind = "127.0.0.1:0";
    const bool is_tls_target =
            (address.get_type() == Address::type_tls);
    if (is_tls_target)
        securityModel = SNMP_SECURITY_MODEL_TSM;
#endif

    char *ptr;

    for (int x = 2 + oid_count; x < argc; x++) {
#ifdef HAVE_TLSTM
        // Long-form TLS options. Each is "--name=value".
        if (strncmp(argv[x], "--tls-version=", 14) == 0) {
            tls_version = argv[x] + 14;
            continue;
        }
        if (strncmp(argv[x], "--key-store=", 12) == 0) {
            tls_key_store = argv[x] + 12;
            continue;
        }
        if (strncmp(argv[x], "--key=", 6) == 0) {
            tls_key = argv[x] + 6;
            continue;
        }
        if (strncmp(argv[x], "--key-store-pass=", 17) == 0) {
            tls_key_store_pass = argv[x] + 17;
            continue;
        }
        if (strncmp(argv[x], "--trust-store=", 14) == 0) {
            tls_trust_store = argv[x] + 14;
            continue;
        }
        if (strncmp(argv[x], "--trust-store-pass=", 19) == 0) {
            tls_trust_store_pass = argv[x] + 19;
            continue;
        }
        if (strncmp(argv[x], "--tls-local-bind=", 17) == 0) {
            tls_local_bind = argv[x] + 17;
            continue;
        }
#endif
        if (strstr(argv[x], "-v2") != 0) {
            // parse for version
            version = version2c;
            continue;
        }
        if (strstr(argv[x], "-v1") != 0) {
            version = version1;
            continue;
        }
        if (strstr(argv[x], "-r") != 0) {
            // parse for retries
            ptr = argv[x];
            ptr++;
            ptr++;
            retries = atoi(ptr);
            if ((retries < 0) || (retries > 5)) retries = 1;
            continue;
        }
        if (strstr(argv[x], "-t") != 0) {
            // parse for timeout
            ptr = argv[x];
            ptr++;
            ptr++;
            timeout = atoi(ptr);
            if ((timeout < 100) || (timeout > 500)) timeout = 100;
            continue;
        }
        if (strstr(argv[x], "-C") != 0) {
            ptr = argv[x];
            ptr++;
            ptr++;
            community = ptr;
            continue;
        }
        if (strstr(argv[x], "-P") != 0) {
            ptr = argv[x];
            ptr++;
            ptr++;
            sscanf(ptr, "%hu", &port);
            port_overridden = true;
            continue;
        }

#ifdef WITH_LOG_PROFILES
        if (strstr(argv[x], "-L") != 0) {
            ptr = argv[x];
            ptr++;
            ptr++;
            DefaultLog::log()->set_profile(ptr);
            continue;
        }
#endif

#ifdef _SNMPv3
        if (strstr(argv[x], "-v3") != 0) {
            version = version3;
            continue;
        }
        if (strstr(argv[x], "-auth") != 0) {
            ptr = argv[x];
            ptr += 5;
            if (strcasecmp(ptr, "SHA") == 0)
                authProtocol = SNMP_AUTHPROTOCOL_HMACSHA;
            else if (strcasecmp(ptr, "MD5") == 0)
                authProtocol = SNMP_AUTHPROTOCOL_HMACMD5;
            else if (strcasecmp(ptr, "HMAC128SHA224") == 0)
                authProtocol = SNMP_AUTHPROTOCOL_HMAC128SHA224;
            else if (strcasecmp(ptr, "HMAC192SHA256") == 0)
                authProtocol = SNMP_AUTHPROTOCOL_HMAC192SHA256;
            else if (strcasecmp(ptr, "HMAC256SHA384") == 0)
                authProtocol = SNMP_AUTHPROTOCOL_HMAC256SHA384;
            else if (strcasecmp(ptr, "HMAC384SHA512") == 0)
                authProtocol = SNMP_AUTHPROTOCOL_HMAC384SHA512;
            else if (strcasecmp(ptr, "NONE") == 0)
                authProtocol = SNMP_AUTHPROTOCOL_NONE;
            else
                std::cout << "Warning: ignoring unknown auth protocol: " << ptr << std::endl;
            continue;
        }
        if (strstr(argv[x], "-priv") != 0) {
            ptr = argv[x];
            ptr += 5;
            if (strcasecmp(ptr, "DES") == 0)
                privProtocol = SNMP_PRIVPROTOCOL_DES;
            else if (strcasecmp(ptr, "3DESEDE") == 0)
                privProtocol = SNMP_PRIVPROTOCOL_3DESEDE;
            else if (strcasecmp(ptr, "IDEA") == 0)
                privProtocol = SNMP_PRIVPROTOCOL_IDEA;
            else if (strcasecmp(ptr, "AES128") == 0)
                privProtocol = SNMP_PRIVPROTOCOL_AES128;
            else if (strcasecmp(ptr, "AES192") == 0)
                privProtocol = SNMP_PRIVPROTOCOL_AES192;
            else if (strcasecmp(ptr, "AES256") == 0)
                privProtocol = SNMP_PRIVPROTOCOL_AES256;
            else if (strcasecmp(ptr, "NONE") == 0)
                privProtocol = SNMP_PRIVPROTOCOL_NONE;
            else
                std::cout << "Warning: ignoring unknown priv protocol: " << ptr << std::endl;
            continue;
        }
        if (strstr(argv[x], "-sn") != 0) {
            ptr = argv[x];
            ptr += 3;
            securityName = ptr;
            continue;
        }
        if (strstr(argv[x], "-sl") != 0) {
            ptr = argv[x];
            ptr += 3;
            securityLevel = atoi(ptr);
            if ((securityLevel < SNMP_SECURITY_LEVEL_NOAUTH_NOPRIV) ||
                (securityLevel > SNMP_SECURITY_LEVEL_AUTH_PRIV))
                securityLevel = SNMP_SECURITY_LEVEL_AUTH_PRIV;
            continue;
        }
        if (strstr(argv[x], "-sm") != 0) {
            ptr = argv[x];
            ptr += 3;
            securityModel = atoi(ptr);
            if ((securityModel < SNMP_SECURITY_MODEL_V1) ||
                (securityModel > SNMP_SECURITY_MODEL_TSM))
                securityModel = SNMP_SECURITY_MODEL_USM;
            continue;
        }
        if (strstr(argv[x], "-cn") != 0) {
            ptr = argv[x];
            ptr += 3;
            contextName = ptr;
            continue;
        }
        if (strstr(argv[x], "-ce") != 0) {
            ptr = argv[x];
            ptr += 3;
            contextEngineID = OctetStr::from_hex_string(ptr);
            continue;
        }
        if (strstr(argv[x], "-ua") != 0) {
            ptr = argv[x];
            ptr += 3;
            authPassword = ptr;
            continue;
        }
        if (strstr(argv[x], "-up") != 0) {
            ptr = argv[x];
            ptr += 3;
            privPassword = ptr;
            continue;
        }
#endif

        std::cout << "Error: unknown parameter: " << argv[x] << "\n";
        usage();
    }

#ifdef HAVE_TLSTM
    // TLS implies SNMPv3 with TSM. Force the appropriate values.
    if (is_tls_target) {
        version = version3;
        if (securityModel != SNMP_SECURITY_MODEL_TSM) {
            std::cout << "Note: TLS target requires TSM; forcing securityModel = 4"
                    << std::endl;
            securityModel = SNMP_SECURITY_MODEL_TSM;
        }
        if (tls_key_store.empty()) {
            std::cout << "Error: --key-store=FILE is required for tls: targets"
                    << std::endl;
            return 1;
        }
        if (tls_key.empty()) tls_key = tls_key_store; // assume combined PEM
    }
#endif

    //----------[ create a SNMP++ session ]-----------------------------------
    int status;
    // bind to any port and use IPv6 if needed
    Snmp snmp(status, 0, (address.get_ip_version() == Address::version_ipv6));

    if (status != SNMP_CLASS_SUCCESS) {
        std::cout << "SNMP++ Session Create Fail, " << snmp.error_msg(status) << "\n";
        return 1;
    }

#ifdef HAVE_TLSTM
    CliTlsTmSecurityCallback *tls_cb = 0;
    TLSTM *tlstm = 0;
    if (is_tls_target) {
        TcpAddress bind_addr(tls_local_bind.c_str());
        if (!bind_addr.valid()) {
            std::cout << "Error: --tls-local-bind value is not a valid address: "
                    << tls_local_bind << std::endl;
            return 1;
        }
        tls_cb = new CliTlsTmSecurityCallback(
            securityName.get_printable(),
            /*local_alias=*/"");
        tlstm = new TLSTM(bind_addr, tls_key_store, tls_key,
                          tls_trust_store, tls_cb);
        if (!tlstm->set_min_tls_version(tls_version))
            std::cout << "Warning: TLS version not recognized; using TLS 1.2"
                    << std::endl;
        if (!tls_key_store_pass.empty())
            tlstm->set_key_passphrase(tls_key_store_pass);
        tlstm->set_trust_store_passphrase(tls_trust_store_pass);
        if (!snmp.add_transport_mapping(tlstm)) {
            std::cout << "Error: failed to add TLSTM transport to Snmp session"
                    << std::endl;
            return 1;
        }
        std::cout << "TLS transport configured:"
                << " version=" << tls_version
                << " key-store=" << tls_key_store
                << " key=" << tls_key
                << " trust-store=" << (tls_trust_store.empty()
                                           ? "<system>"
                                           : tls_trust_store)
                << " bind=" << tls_local_bind
                << std::endl;
    }
#endif

    //---------[ init SnmpV3 ]--------------------------------------------
#ifdef _SNMPv3
    if (version == version3) {
        const char *engineId = "snmpNext";
        const char *filename = "snmpv3_boot_counter";
        unsigned int snmpEngineBoots = 0;
        int status;

        status = getBootCounter(filename, engineId, snmpEngineBoots);
        if ((status != SNMPv3_OK) && (status < SNMPv3_FILEOPEN_ERROR)) {
            std::cout << "Error loading snmpEngineBoots counter: " << status << std::endl;
            return 1;
        }
        snmpEngineBoots++;
        status = saveBootCounter(filename, engineId, snmpEngineBoots);
        if (status != SNMPv3_OK) {
            std::cout << "Error saving snmpEngineBoots counter: " << status << std::endl;
            return 1;
        }

        int construct_status;
        v3_MP = new v3MP(engineId, snmpEngineBoots, construct_status);
        if (construct_status != SNMPv3_MP_OK) {
            std::cout << "Error initializing v3MP: " << construct_status << std::endl;
            return 1;
        }

        // For TSM the SNMP user is identified by the transport-layer
        // tmSecurityName (derived from the peer certificate); no USM
        // user setup is needed.
        if (securityModel == SNMP_SECURITY_MODEL_USM) {
            USM *usm = v3_MP->get_usm();
            usm->add_usm_user(securityName,
                              authProtocol, privProtocol,
                              authPassword, privPassword);
        }
    } else {
        // MUST create a dummy v3MP object if _SNMPv3 is enabled!
        int construct_status;
        v3_MP = new v3MP("dummy", 0, construct_status);
    }

    snmp.set_mpv3(v3_MP); // must be set since 3.4.0
#endif

    //--------[ build up SNMP++ object needed ]-------------------------------
    Pdu pdu; // construct a Pdu object
    Vb vb; // construct a Vb object
    vb.set_oid(oid); // set the Oid portion of the Vb
    pdu += vb; // add the vb to the Pdu

    // Preserve a port that came from the URL ("tls:host:port",
    // "tcp:host:port") unless the caller explicitly overrode it with
    // -P. Without this guard the URL port is silently replaced by 161.
    if (port_overridden)
        address.set_port(port);
    CTarget ctarget(address); // make a target using the address
#ifdef _SNMPv3
    UTarget utarget(address);

    if (version == version3) {
        utarget.set_version(version); // set the SNMP version SNMPV1 or V2 or V3
        utarget.set_retry(retries); // set the number of auto retries
        utarget.set_timeout(timeout); // set timeout
        utarget.set_security_model(securityModel);
        utarget.set_security_name(securityName);
        pdu.set_security_level(securityLevel);
        pdu.set_context_name(contextName);
        pdu.set_context_engine_id(contextEngineID);
    } else {
#endif
        ctarget.set_version(version); // set the SNMP version SNMPV1 or V2
        ctarget.set_retry(retries); // set the number of auto retries
        ctarget.set_timeout(timeout); // set timeout
        ctarget.set_readcommunity(community); // set the read community name
#ifdef _SNMPv3
    }
#endif

    //-------[ issue the request, blocked mode ]-----------------------------
    std::cout << "SNMP++ GetNext to " << argv[1] << " SNMPV"
#ifdef _SNMPv3
            << ((version == version3) ? (version) : (version + 1))
#else
              << (version + 1)
#endif
            << " Retries=" << retries
            << " Timeout=" << timeout * 10 << "ms";
#ifdef _SNMPv3
    if (version == version3)
        std::cout << std::endl
                << "securityName= " << securityName.get_printable()
                << ", securityLevel= " << securityLevel
                << ", securityModel= " << securityModel << std::endl
                << "contextName= " << contextName.get_printable()
                << ", contextEngineID= " << contextEngineID.get_printable()
                << std::endl;
    else
#endif
        std::cout << " Community=" << community.get_printable() << std::endl << std::flush;

    SnmpTarget *target;
#ifdef _SNMPv3
    if (version == version3)
        target = &utarget;
    else
#endif
        target = &ctarget;

#ifdef HAVE_TLSTM
    // Eagerly establish the TLS connection so the Snmp event loop can
    // observe outbound.fd via TLSTM::get_socket() when it routes the
    // response back to this transport.
    if (tlstm) {
        int rc = tlstm->connect(address);
        if (rc != SNMP_CLASS_SUCCESS) {
            std::cout << "TLS connect failed (" << snmp.error_msg(rc) << ")"
                    << std::endl;
            return 1;
        }

        // RFC 5343 contextEngineID discovery: TSM has no authoritative
        // engineID, so we do a one-shot GET for snmpEngineID.0 with the
        // well-known localEngineID before the user's actual request.
        // Success caches the engineID on the target / engine_id_table.
        if (version == version3 &&
            securityModel == SNMP_SECURITY_MODEL_TSM &&
            contextEngineID.len() == 0) {
            OctetStr discovered;
            int drc = snmp.discover_engine_id_5343(utarget, discovered);
            if (drc == SNMP_CLASS_SUCCESS) {
                std::cout << "RFC 5343 contextEngineID discovered: "
                        << discovered.get_printable_hex() << std::endl;
            } else {
                std::cout << "RFC 5343 contextEngineID discovery failed: "
                        << snmp.error_msg(drc) << " (" << drc << ")"
                        << std::endl
                        << "Continuing — the GET-NEXT will fall back to "
                        "localEngineID as contextEngineID."
                        << std::endl;
            }
        }
    }
#endif

    status = snmp.get_next(pdu, *target);

    if (status == SNMP_CLASS_SUCCESS) {
        pdu.get_vb(vb, 0);
#ifdef _SNMPv3
        if (pdu.get_type() == REPORT_MSG) {
            std::cout << "Received a report pdu: "
                    << snmp.error_msg(vb.get_printable_oid()) << std::endl;
        }
#endif
        std::cout << "Oid = " << vb.get_printable_oid() << std::endl
                << "Value = " << vb.get_printable_value() << std::endl;
    } else {
        std::cout << "SNMP++ GetNext Error, " << snmp.error_msg(status)
                << " (" << status << ")" << std::endl;
    }

    Snmp::socket_cleanup(); // Shut down socket subsystem
#ifdef HAVE_TLSTM
    // The TLSTM object is owned by Snmp (deleted in Snmp::~Snmp).
    // The security callback was supplied by us and must be deleted
    // after the TLSTM that holds a pointer to it.
    delete tls_cb;
#endif
#ifdef _SNMPv3
#if defined(_USE_OPENSSL) && OPENSSL_VERSION_NUMBER >= 0x30000000
    AuthPriv::unload_openssl_legacy_provider();
#endif
    delete v3_MP;
#endif
}
