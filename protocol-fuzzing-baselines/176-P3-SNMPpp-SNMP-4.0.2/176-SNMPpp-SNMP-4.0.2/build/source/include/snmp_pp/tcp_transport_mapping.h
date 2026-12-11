/*_############################################################################
  _## 
  _##  tcp_transport_mapping.h  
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
#ifndef _SNMP_TCP_TRANSPORT_MAPPING_H_
#define _SNMP_TCP_TRANSPORT_MAPPING_H_

#include "snmp_pp/transport_mapping.h"
#include "snmp_pp/uxsnmp.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

/**
 * TcpTransportMapping carries SNMP messages over TCP (RFC 3430).
 *
 * A single instance can act in two roles:
 *
 *  - <b>Client</b>: constructed with an ephemeral local port (port 0). The
 *    first send() connect()s to the target and reuses the connection for
 *    subsequent sends. recv() reads the framed response on that socket.
 *
 *  - <b>Server</b> (agent responder): constructed with a fixed local port,
 *    the constructor bind()s and listen()s. recv() accept()s one inbound
 *    connection and reads a full SNMP message from it; send() writes the
 *    response back on that same connection. get_socket() returns the active
 *    inbound connection while one is open (so a poll/select loop keeps
 *    watching it for further requests) and the listening socket otherwise
 *    (so a new connection can be accepted once the previous one closes).
 *
 * SNMP messages are self-delimiting ASN.1 SEQUENCEs; recv() frames a
 * message by parsing the BER length of the outer SEQUENCE, mirroring the
 * TLSTM implementation. Like TLSTM, this class services at most one inbound
 * connection at a time.
 */
class DLLOPT TcpTransportMapping : public TransportMapping
{
 public:
  /**
   * Constructor with address. If @p addr carries a non-zero port the socket
   * is bound and put into the listening state (server role); otherwise only
   * a socket is created for later client-side connect() (send()).
   */
  TcpTransportMapping(const TcpAddress &addr);

  /**
   * Destructor.
   */
  virtual ~TcpTransportMapping();

  virtual const Address& get_address() const { return listen_address; }

  virtual int send(const Address &address,
                   const unsigned char *message,
                   const unsigned int length);

  virtual int recv(Address &address,
                   unsigned char *message,
                   unsigned int &length,
                   const unsigned int max_length);

  virtual int close();

  virtual Address::addr_type get_addr_type() const { return Address::type_tcp; }

  virtual TransportMapping* clone() const { return new TcpTransportMapping(listen_address); }

  /**
   * Return the socket the event loop should watch: the active inbound
   * connection while one is open, otherwise the listening/bound socket.
   */
  SnmpSocket get_socket() const
    { return (inbound_fd != INVALID_SOCKET) ? inbound_fd : fd; }

 protected:
  /// Read one full ASN.1-framed SNMP message from @p sock. Returns
  /// SNMP_CLASS_SUCCESS and sets @p length on success.
  int read_framed(SnmpSocket sock, unsigned char *message,
                  unsigned int &length, const unsigned int max_length);

  TcpAddress listen_address;
  SnmpSocket fd;          ///< listening socket (server) or connect socket (client)
  bool       listening;   ///< true if fd is in the listening state (server role)
  SnmpSocket inbound_fd;  ///< currently accepted server-side connection
  TcpAddress inbound_peer;///< peer address of inbound_fd
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMP_TCP_TRANSPORT_MAPPING_H_
