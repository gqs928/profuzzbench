/*_############################################################################
  _## 
  _##  tcp_transport_mapping.cpp  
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
#include "snmp_pp/tcp_transport_mapping.h"
#include "snmp_pp/log.h"
#include "snmp_pp/snmperrs.h"

#include <arpa/inet.h>
#include <string.h>

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

static const char *loggerModuleName = "snmp++.tcp_transport_mapping";

#ifdef WIN32
#define SAFE_CLOSE_SOCKET(s) ::closesocket(s)
#else
#define SAFE_CLOSE_SOCKET(s) ::close(s)
#endif

// Parse the ASN.1 SEQUENCE header at @p buf to determine the total wire
// length of one SNMP message. Returns -1 on a short or malformed header
// and the total wire length (header + content) otherwise.
static int parse_ber_sequence_total_length(const unsigned char *buf, int n)
{
  if (n < 2) return -1;
  if (buf[0] != 0x30) return -1;
  unsigned int length;
  int header_len;
  if ((buf[1] & 0x80) == 0)
  {
    length = buf[1];
    header_len = 2;
  }
  else
  {
    int num_bytes = buf[1] & 0x7f;
    if (num_bytes == 0 || num_bytes > 4) return -1;
    if (n < 2 + num_bytes) return -1;
    length = 0;
    for (int i = 0; i < num_bytes; ++i)
      length = (length << 8) | buf[2 + i];
    header_len = 2 + num_bytes;
  }
  return header_len + (int) length;
}

static void set_tcp_address_from_sockaddr(const SocketAddrType &from_addr,
                                          TcpAddress &out)
{
  if (((const struct sockaddr *)&from_addr)->sa_family == AF_INET)
  {
    TcpAddress a(inet_ntoa(((sockaddr_in &)from_addr).sin_addr));
    a.set_port(ntohs(((sockaddr_in &)from_addr).sin_port));
    out = a;
  }
#ifdef SNMP_PP_IPv6
  else if (((const struct sockaddr *)&from_addr)->sa_family == AF_INET6)
  {
    char tmp[INET6_ADDRSTRLEN + 1];
    inet_ntop(AF_INET6, &(((sockaddr_in6 &)from_addr).sin6_addr),
              tmp, INET6_ADDRSTRLEN);
    TcpAddress a(tmp);
    a.set_port(ntohs(((sockaddr_in6 &)from_addr).sin6_port));
    if (((sockaddr_in6 &)from_addr).sin6_scope_id != 0)
      a.set_scope(((sockaddr_in6 &)from_addr).sin6_scope_id);
    out = a;
  }
#endif
}

TcpTransportMapping::TcpTransportMapping(const TcpAddress &addr)
  : listen_address(addr), fd(INVALID_SOCKET), listening(false),
    inbound_fd(INVALID_SOCKET)
{
  // create socket
  int domain = AF_INET;
#ifdef SNMP_PP_IPv6
  if (listen_address.get_ip_version() == Address::version_ipv6)
    domain = AF_INET6;
#endif

  fd = socket(domain, SOCK_STREAM, 0);
  if (fd == INVALID_SOCKET)
  {
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TcpTransportMapping: socket failed");
    LOG_END;
    return;
  }

  int reuse = 1;
  ::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (char *)&reuse, sizeof(reuse));

  SocketAddrType socket_addr;
  SocketLengthType socket_addr_len = sizeof(socket_addr);
  if (listen_address.get_socket_address((struct sockaddr *)&socket_addr, &socket_addr_len))
  {
    if (bind(fd, (struct sockaddr *)&socket_addr, socket_addr_len) < 0)
    {
      LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
      LOG("TcpTransportMapping: bind failed");
      LOG(strerror(errno));
      LOG_END;
      SAFE_CLOSE_SOCKET(fd);
      fd = INVALID_SOCKET;
      return;
    }
  }

  // A non-zero port means this mapping is meant to serve incoming
  // connections (agent responder role): put the socket into listen state.
  // A zero port is a client mapping used for outbound connect() only.
  if (listen_address.get_port() != 0)
  {
    if (listen(fd, 8) < 0)
    {
      LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
      LOG("TcpTransportMapping: listen failed");
      LOG(strerror(errno));
      LOG_END;
      SAFE_CLOSE_SOCKET(fd);
      fd = INVALID_SOCKET;
      return;
    }
    listening = true;
    LOG_BEGIN(loggerModuleName, DEBUG_LOG | 1);
    LOG("TcpTransportMapping: listening at");
    LOG(listen_address.get_printable());
    LOG_END;
  }
}

TcpTransportMapping::~TcpTransportMapping()
{
  close();
}

int TcpTransportMapping::close()
{
  if (inbound_fd != INVALID_SOCKET)
  {
    SAFE_CLOSE_SOCKET(inbound_fd);
    inbound_fd = INVALID_SOCKET;
  }
  if (fd != INVALID_SOCKET)
  {
    SAFE_CLOSE_SOCKET(fd);
    fd = INVALID_SOCKET;
  }
  return SNMP_CLASS_SUCCESS;
}

int TcpTransportMapping::read_framed(SnmpSocket sock, unsigned char *message,
                                     unsigned int &length,
                                     const unsigned int max_length)
{
  unsigned int collected = 0;
  while (collected < max_length)
  {
    int n = ::recv(sock, (char *)(message + collected),
                   (int)(max_length - collected), 0);
    if (n <= 0)
      return SNMP_CLASS_TL_FAILED;   // connection closed or error
    collected += (unsigned int) n;

    int total = parse_ber_sequence_total_length(message, (int) collected);
    if (total > 0 && (unsigned int) total <= collected)
    {
      length = collected;   // return everything received; the message is
                            // self-delimiting and the parser validated it
      return SNMP_CLASS_SUCCESS;
    }
    if (total > 0 && (unsigned int) total > max_length)
      return SNMP_CLASS_ERROR;
  }
  return SNMP_CLASS_ERROR;
}

int TcpTransportMapping::send(const Address &address,
                             const unsigned char *message,
                             const unsigned int length)
{
  // Server response: write on the accepted inbound connection.
  if (inbound_fd != INVALID_SOCKET)
  {
    LOG_BEGIN(loggerModuleName, DEBUG_LOG | 1);
    LOG("TcpTransportMapping: sending response on inbound connection (len)");
    LOG(length);
    LOG_END;

    int bytes_sent = ::send(inbound_fd, (const char *)message, length, 0);
    if (bytes_sent < 0)
    {
      LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
      LOG("TcpTransportMapping: send on inbound connection failed");
      LOG(strerror(errno));
      LOG_END;
      return SNMP_CLASS_TL_FAILED;
    }
    return SNMP_CLASS_SUCCESS;
  }

  if (fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;

  // A listening server socket cannot be used to connect() out.
  if (listening)
  {
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TcpTransportMapping: no inbound connection to respond on");
    LOG_END;
    return SNMP_CLASS_TL_FAILED;
  }

  // Client role: connect (idempotent) then send.
  SocketAddrType target_addr;
  SocketLengthType target_addr_len = sizeof(target_addr);

  if (!((Address&)address).get_socket_address((struct sockaddr *)&target_addr, &target_addr_len))
    return SNMP_CLASS_INVALID_ADDRESS;

  LOG_BEGIN(loggerModuleName, DEBUG_LOG | 1);
  LOG("TcpTransportMapping: connecting to");
  LOG(address.get_printable());
  LOG_END;

  if (connect(fd, (struct sockaddr *)&target_addr, target_addr_len) < 0)
  {
#ifdef WIN32
    if (WSAGetLastError() != WSAEISCONN)
#else
    if (errno != EISCONN)
#endif
    {
        LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
        LOG("TcpTransportMapping: connect failed");
        LOG(strerror(errno));
        LOG_END;
        return SNMP_CLASS_TL_FAILED;
    }
  }

  int bytes_sent = ::send(fd, (const char *)message, length, 0);
  if (bytes_sent < 0)
  {
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TcpTransportMapping: send failed");
    LOG(strerror(errno));
    LOG_END;
    return SNMP_CLASS_TL_FAILED;
  }

  return SNMP_CLASS_SUCCESS;
}

int TcpTransportMapping::recv(Address &address,
                             unsigned char *message,
                             unsigned int &length,
                             const unsigned int max_length)
{
  if (fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;

  // Server role: accept one connection (if none open) and read from it.
  if (listening)
  {
    if (inbound_fd == INVALID_SOCKET)
    {
      SocketAddrType peer;
      SocketLengthType peer_len = sizeof(peer);
      inbound_fd = ::accept(fd, (struct sockaddr *)&peer, &peer_len);
      if (inbound_fd == INVALID_SOCKET)
        return SNMP_CLASS_TL_FAILED;

      set_tcp_address_from_sockaddr(peer, inbound_peer);
      LOG_BEGIN(loggerModuleName, DEBUG_LOG | 1);
      LOG("TcpTransportMapping: accepted connection from");
      LOG(inbound_peer.get_printable());
      LOG_END;
    }

    address = inbound_peer;
    int status = read_framed(inbound_fd, message, length, max_length);
    if (status != SNMP_CLASS_SUCCESS)
    {
      // Connection closed or framing error: tear it down so the next
      // recv() accepts a fresh connection.
      SAFE_CLOSE_SOCKET(inbound_fd);
      inbound_fd = INVALID_SOCKET;
      return status;
    }
    return SNMP_CLASS_SUCCESS;
  }

  // Client role: read the framed response on the connected socket.
  SocketAddrType from_addr;
  SocketLengthType from_addr_len = sizeof(from_addr);
  if (getpeername(fd, (struct sockaddr *)&from_addr, &from_addr_len) == 0)
  {
    TcpAddress peer;
    set_tcp_address_from_sockaddr(from_addr, peer);
    address = peer;
  }
  return read_framed(fd, message, length, max_length);
}

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif
