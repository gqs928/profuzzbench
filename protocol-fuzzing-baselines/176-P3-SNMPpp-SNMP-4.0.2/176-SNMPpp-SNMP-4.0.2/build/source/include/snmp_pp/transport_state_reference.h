/*_############################################################################
  _## 
  _##  transport_state_reference.h  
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

#ifndef _SNMP_TRANSPORT_STATE_REFERENCE_H_
#define _SNMP_TRANSPORT_STATE_REFERENCE_H_

#include <libsnmp.h>
#include "snmp_pp/config_snmp_pp.h"
#include "snmp_pp/octet.h"
#include "snmp_pp/address.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

class TransportMapping;

/**
 * TransportStateReference carries per-message transport-layer security
 * information across the boundary between a transport mapping and the
 * SNMPv3 message processing / security model layers, as described in
 * RFC 5590 (Transport Subsystem for SNMP).
 *
 * For non-secure transports (UDP, plain TCP) a default-constructed
 * TransportStateReference is passed; @c transport_security_valid is
 * false and the security model is expected to ignore it.
 *
 * For secure transports (TLSTM per RFC 6353, in the future DTLSTM/SSHTM)
 * the transport populates the reference once the handshake yields a
 * tmSecurityName.
 */
class DLLOPT TransportStateReference
{
 public:
  TransportStateReference()
    : transport(0),
      requested_security_level(0),
      transport_security_level(0),
      same_security_for_response(false),
      session_id(0),
      transport_security_valid(false)
  {}

  /// Back-reference to the transport mapping that produced/consumes this
  /// reference (may be NULL when constructed by an application).
  TransportMapping *transport;

  /// Peer address (source for inbound, destination for outbound).
  GenAddress address;

  /// tmSecurityName as derived from the transport layer (e.g. mapped
  /// from an X.509 certificate by a TlsTmSecurityCallback).
  OctetStr security_name;

  /// Requested SNMP security level (one of SNMP_SECURITY_LEVEL_*).
  int requested_security_level;

  /// Security level actually provided by the transport (TLS: authPriv).
  int transport_security_level;

  /// When true, a response is to be sent back with the same security
  /// (RFC 5591 §3.2 "same security").
  bool same_security_for_response;

  /// Opaque per-connection session identifier (TLS session id hash).
  unsigned long long session_id;

  /// True once the transport has finished authenticating the peer and
  /// the other fields are usable by the security model.
  bool transport_security_valid;
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMP_TRANSPORT_STATE_REFERENCE_H_
