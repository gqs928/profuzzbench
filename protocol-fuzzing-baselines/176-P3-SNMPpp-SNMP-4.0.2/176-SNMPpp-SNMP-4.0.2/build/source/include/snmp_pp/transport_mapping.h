/*_############################################################################
  _## 
  _##  transport_mapping.h  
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
#ifndef _SNMP_TRANSPORT_MAPPING_H_
#define _SNMP_TRANSPORT_MAPPING_H_

#include "snmp_pp/config_snmp_pp.h"
#include "snmp_pp/address.h"
#include "snmp_pp/pdu.h"
#include "snmp_pp/snmperrs.h"
#include "snmp_pp/transport_state_reference.h"

#ifndef INVALID_SOCKET
#define INVALID_SOCKET ((SnmpSocket)(~0))
#endif

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

class Snmp;

/**
 * The TransportMapping class is an abstract base class for SNMP
 * transport mappings.
 */
class DLLOPT TransportMapping
{
 public:
  /**
   * Destructor.
   */
  virtual ~TransportMapping() {}

  /**
   * Get the listen address of this transport mapping.
   *
   * @return
   *    the listen address.
   */
  virtual const Address& get_address() const = 0;

  /**
   * Send a SNMP message using this transport mapping.
   *
   * @param address
   *    the target address.
   * @param message
   *    the message to send.
   * @param length
   *    the length of the message.
   * @return
   *    SNMP_CLASS_SUCCESS on success, or an error code on failure.
   */
  virtual int send(const Address &address,
                   const unsigned char *message,
                   const unsigned int length) = 0;

  /**
   * Receive a SNMP message using this transport mapping.
   *
   * @param address
   *    the source address (output).
   * @param message
   *    the buffer to receive the message (output).
   * @param length
   *    the length of the received message (output).
   * @param max_length
   *    the maximum length of the buffer.
   * @return
   *    SNMP_CLASS_SUCCESS on success, or an error code on failure.
   */
  virtual int recv(Address &address,
                   unsigned char *message,
                   unsigned int &length,
                   const unsigned int max_length) = 0;

  /**
   * Close the transport mapping.
   *
   * @return
   *    SNMP_CLASS_SUCCESS on success, or an error code on failure.
   */
  virtual int close() = 0;

  /**
   * Get the type of this transport mapping.
   *
   * @return
   *    the address type supported by this transport mapping.
   */
  virtual Address::addr_type get_addr_type() const = 0;

  /**
   * Clone this transport mapping.
   *
   * @return
   *    a pointer to the new transport mapping.
   */
  virtual TransportMapping* clone() const = 0;

  /**
   * Send a SNMP message and supply a TransportStateReference. This
   * overload exists so secure transports (TLSTM) can pick the right
   * outbound TLS session / certificate based on @p tmStateRef. The
   * default implementation simply forwards to send() without the
   * reference, which is the right thing for UDP/TCP.
   */
  virtual int send(const Address &address,
                   const unsigned char *message,
                   const unsigned int length,
                   TransportStateReference * /*tmStateRef*/)
  { return send(address, message, length); }

  /**
   * Receive a SNMP message and populate @p tmStateRef with the
   * transport-layer security information for this message (peer
   * tmSecurityName, transport security level, ...). For non-secure
   * transports the field @c transport_security_valid is left false and
   * the rest of the reference is untouched.
   */
  virtual int recv(Address &address,
                   unsigned char *message,
                   unsigned int &length,
                   const unsigned int max_length,
                   TransportStateReference * /*tmStateRef*/)
  { return recv(address, message, length, max_length); }

  /**
   * True if this transport provides cryptographic peer authentication
   * (TLSTM, DTLSTM, ...). The default implementation returns false;
   * secure transports override.
   */
  virtual bool is_secure_transport() const { return false; }

  /**
   * Return the underlying OS socket handle for select/poll-style event
   * loops. Subclasses that have a single addressable socket override;
   * the default returns INVALID_SOCKET so callers must consult a
   * subclass-specific accessor.
   */
  virtual SnmpSocket get_socket() const { return INVALID_SOCKET; }
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMP_TRANSPORT_MAPPING_H_
