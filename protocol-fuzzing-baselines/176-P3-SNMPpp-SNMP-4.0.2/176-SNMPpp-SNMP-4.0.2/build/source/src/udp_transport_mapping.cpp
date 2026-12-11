/*_############################################################################
  _## 
  _##  udp_transport_mapping.cpp  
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
#include <libsnmp.h>
#include "snmp_pp/udp_transport_mapping.h"
#include "snmp_pp/log.h"
#include "snmp_pp/snmperrs.h"
#include <string.h>
#include <arpa/inet.h>

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {

#endif

static const char *loggerModuleName = "snmp++.udp_transport_mapping";

#ifdef WIN32
#define SAFE_CLOSE_SOCKET(s) ::closesocket(s)
#else
#define SAFE_CLOSE_SOCKET(s) ::close(s)
#endif

UdpTransportMapping::UdpTransportMapping(const UdpAddress &addr)
    : listen_address(addr), fd(INVALID_SOCKET) {
    // create socket
    int domain = AF_INET;
#ifdef SNMP_PP_IPv6
    if (listen_address.get_ip_version() == Address::version_ipv6)
        domain = AF_INET6;
#endif

    fd = socket(domain, SOCK_DGRAM, 0);
    if (fd == INVALID_SOCKET) {
        LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
        LOG("UdpTransportMapping: socket failed");
        LOG_END;
        return;
    }

    // bind socket
    SocketAddrType socket_addr;
    SocketLengthType socket_addr_len = sizeof(socket_addr);
    if (listen_address.get_socket_address((struct sockaddr *) &socket_addr, &socket_addr_len)) {
        if (bind(fd, (struct sockaddr *) &socket_addr, socket_addr_len) < 0) {
            LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
            LOG("UdpTransportMapping: bind failed");
            LOG_END;
            SAFE_CLOSE_SOCKET(fd);
            fd = INVALID_SOCKET;
        }
    }
}

UdpTransportMapping::~UdpTransportMapping() {
    close();
}

int UdpTransportMapping::close() {
    if (fd != INVALID_SOCKET) {
        SAFE_CLOSE_SOCKET(fd);
        fd = INVALID_SOCKET;
    }
    return SNMP_CLASS_SUCCESS;
}

int UdpTransportMapping::send(const Address &address,
                              const unsigned char *message,
                              const unsigned int length) {
    if (fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;

    SocketAddrType target_addr;
    SocketLengthType target_addr_len = sizeof(target_addr);

    if (!((Address &) address).get_socket_address((struct sockaddr *) &target_addr, &target_addr_len))
        return SNMP_CLASS_INVALID_ADDRESS;

    int bytes_sent = sendto(fd, (const char *) message, length, 0,
                            (struct sockaddr *) &target_addr, target_addr_len);

    if (bytes_sent < 0)
        return SNMP_CLASS_TL_FAILED;

    return SNMP_CLASS_SUCCESS;
}

int UdpTransportMapping::recv(Address &address,
                              unsigned char *message,
                              unsigned int &length,
                              const unsigned int max_length) {
    if (fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;

    SocketAddrType from_addr;
    SocketLengthType from_addr_len = sizeof(from_addr);

    int bytes_received = recvfrom(fd, (char *) message, max_length, 0,
                                  (struct sockaddr *) &from_addr, &from_addr_len);

    if (bytes_received < 0)
        return SNMP_CLASS_TL_FAILED;

    length = (unsigned int) bytes_received;

    // set address
    if (from_addr.ss_family == AF_INET) {
        UdpAddress ipv4_addr(inet_ntoa(((sockaddr_in &) from_addr).sin_addr));
        ipv4_addr.set_port(ntohs(((sockaddr_in &) from_addr).sin_port));
        address = ipv4_addr;
    }
#ifdef SNMP_PP_IPv6
  else if (from_addr.ss_family == AF_INET6) {
        char tmp_buffer[INET6_ADDRSTRLEN + 1];
        inet_ntop(AF_INET6, &(((sockaddr_in6 &) from_addr).sin6_addr),
                  tmp_buffer, INET6_ADDRSTRLEN);
        UdpAddress ipv6_addr(tmp_buffer);
        ipv6_addr.set_port(ntohs(((sockaddr_in6 &) from_addr).sin6_port));
        if (((sockaddr_in6 &) from_addr).sin6_scope_id != 0)
            ipv6_addr.set_scope(((sockaddr_in6 &) from_addr).sin6_scope_id);
        address = ipv6_addr;
    }
#endif

    return SNMP_CLASS_SUCCESS;
}

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif
