/*_############################################################################
  _## 
  _##  security_model.h  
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

#ifndef _SNMP_SECURITY_MODEL_H_
#define _SNMP_SECURITY_MODEL_H_

#include <libsnmp.h>
#include "snmp_pp/config_snmp_pp.h"

#ifdef _SNMPv3

#include "snmp_pp/octet.h"
#include "snmp_pp/address.h"
#include "snmp_pp/transport_state_reference.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

/**
 * Abstract base class for per-message security state shared between
 * the inbound and outbound paths of a SecurityModel.
 *
 * The concrete security model (USM, TSM, ...) defines a derived class
 * that holds whatever state it needs to validate the message on
 * receive and to construct the matching response. v3MP treats it as
 * opaque and only ever passes the base pointer.
 */
class DLLOPT SecurityStateReference
{
 public:
  SecurityStateReference() {}
  virtual ~SecurityStateReference() {}
};

/**
 * Abstract base class for SNMPv3 security models.
 *
 * SNMP++ supports more than one security model side-by-side via this
 * interface. v3MP keeps a registry of SecurityModel instances keyed by
 * their security-model number (USM = 3, TSM = 4, ...). Inbound v3
 * messages are dispatched by msgSecurityModel; outbound messages are
 * dispatched by the security model selected on the target / Pdu.
 *
 * Concrete implementations include:
 *  - USM   (RFC 3414, see usm_v3.h)
 *  - TSM   (RFC 5591, see tsm.h)
 */
class DLLOPT SecurityModel
{
 public:
  virtual ~SecurityModel() {}

  /**
   * The security-model identifier (msgSecurityModel field value).
   * RFC 3411 / IANA registry:
   *  - 3 = USM
   *  - 4 = TSM
   */
  virtual int get_id() const = 0;

  /**
   * Allocate a new, empty SecurityStateReference of the type this
   * security model uses. The caller owns the returned object and must
   * release it through delete_security_state_reference().
   */
  virtual SecurityStateReference *get_new_security_state_reference() = 0;

  /**
   * Release a SecurityStateReference previously returned by
   * get_new_security_state_reference() or populated by process_msg().
   */
  virtual void delete_security_state_reference(
                                        SecurityStateReference *ssr) = 0;

  /**
   * True if the model takes part in SNMPv3 engine ID discovery
   * (RFC 3414 §4 — applies to USM, not TSM).
   */
  virtual bool supports_engine_id_discovery() const = 0;

  /**
   * True if the model has an authoritative SNMP engine ID
   * (USM authenticates against one; TSM does not).
   */
  virtual bool has_authoritative_engine_id() const = 0;

  /**
   * Process a received SNMPv3 message according to this security
   * model. Signature mirrors USM::process_msg() so existing call sites
   * remain valid; the trailing TransportStateReference is required by
   * TSM and ignored by USM.
   *
   * @return SNMPv3_USM_OK / SNMPv3_MP_OK on success, otherwise an
   *         implementation-specific error code (see snmperrs.h).
   */
  virtual int process_msg(
             int maxMessageSize,
             unsigned char *securityParameters,
             int securityParametersLength,
             int securityParametersPosition,
             long int securityLevel,
             unsigned char *wholeMsg,
             int wholeMsgLength,
             unsigned char *msgData,
             int msgDataLength,
             OctetStr &security_engine_id,
             OctetStr &security_name,
             unsigned char *scopedPDU,
             int *scopedPDULength,
             long *maxSizeResponseScopedPDU,
             SecurityStateReference *securityStateReference,
             const Address &fromAddress,
             const TransportStateReference *tmStateReference = 0) = 0;

  /**
   * Generate a complete, ready-to-send SNMPv3 message according to
   * this security model.
   */
  virtual int generate_msg(
             unsigned char *globalData,
             int globalDataLength,
             int maxMessageSize,
             const OctetStr &securityEngineID,
             const OctetStr &securityName,
             int  securityLevel,
             unsigned char *scopedPDU,
             int scopedPDULength,
             SecurityStateReference *securityStateReference,
             unsigned char *wholeMsg,
             int *wholeMsgLength,
             const TransportStateReference *tmStateReference = 0) = 0;
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMPv3

#endif // _SNMP_SECURITY_MODEL_H_
