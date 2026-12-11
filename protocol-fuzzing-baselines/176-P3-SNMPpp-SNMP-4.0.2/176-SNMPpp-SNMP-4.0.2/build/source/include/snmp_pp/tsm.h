/*_############################################################################
  _## 
  _##  tsm.h  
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

#ifndef _SNMP_TSM_H_
#define _SNMP_TSM_H_

#include <libsnmp.h>
#include "snmp_pp/config_snmp_pp.h"

#ifdef _SNMPv3

#include "snmp_pp/v3.h"
#include "snmp_pp/octet.h"
#include "snmp_pp/address.h"
#include "snmp_pp/security_model.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

/// Statistics counters defined by RFC 5591 §6.
#define oidTsmStats                        "1.3.6.1.6.3.21.1"
#define oidTsmStatsInvalidCaches           "1.3.6.1.6.3.21.1.1.0"
#define oidTsmStatsInadequateSecurityLevels "1.3.6.1.6.3.21.1.2.0"
#define oidTsmStatsUnknownPrefixes         "1.3.6.1.6.3.21.1.3.0"
#define oidTsmStatsInvalidPrefixes         "1.3.6.1.6.3.21.1.4.0"

/**
 * TSM-specific SecurityStateReference. Carries a snapshot of the
 * TransportStateReference that the secure transport produced for the
 * inbound message so the matching response can be sent with the same
 * security characteristics (RFC 5591 §3.2 "same security").
 */
class DLLOPT TsmSecurityStateReference : public SecurityStateReference
{
 public:
  TsmSecurityStateReference() {}
  virtual ~TsmSecurityStateReference() {}

  /// Snapshot of the inbound transport state.
  TransportStateReference tm_state_reference;
};

/**
 * Transport Security Model (TSM) per RFC 5591.
 *
 * TSM does not authenticate or encrypt at the SNMP layer; instead it
 * relies on the underlying transport (TLSTM, DTLSTM, SSHTM, ...) for
 * peer authentication and confidentiality. It carries the resulting
 * tmSecurityName / transportSecurityLevel from the transport layer
 * into v3MP via a TransportStateReference and caches it for response
 * delivery.
 *
 * Use it by registering an instance on v3MP via
 * v3MP::add_security_model(new TSM(local_engine_id)).
 */
class DLLOPT TSM : public SecurityModel
{
 public:
  /**
   * @param local_engine_id - The local engine id of this entity. TSM
   *   has no authoritative engine id, but the value is reported as
   *   securityEngineID on the wire (RFC 5591 §3.1.1).
   * @param use_prefix - If true, the transport-domain prefix (e.g.
   *   "tls:") is prepended to the securityName as defined in
   *   RFC 5591 §3.1.2. Default: false.
   */
  TSM(const OctetStr &local_engine_id, bool use_prefix = false);

  virtual ~TSM();

  // ---- SecurityModel interface -----------------------------------------

  virtual int get_id() const { return SNMP_SECURITY_MODEL_TSM; }

  virtual SecurityStateReference *get_new_security_state_reference();

  virtual void delete_security_state_reference(SecurityStateReference *ssr);

  virtual bool supports_engine_id_discovery() const { return false; }

  virtual bool has_authoritative_engine_id() const { return false; }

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
             const TransportStateReference *tmStateReference);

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
             const TransportStateReference *tmStateReference);

  // ---- TSM-specific accessors -----------------------------------------

  bool is_use_prefix() const { return use_prefix; }
  void set_use_prefix(bool v) { use_prefix = v; }

  const OctetStr &get_local_engine_id() const { return local_engine_id; }
  void set_local_engine_id(const OctetStr &eid) { local_engine_id = eid; }

  // ---- TSM MIB counters (RFC 5591 §6) ---------------------------------

  unsigned long get_stats_invalid_caches() const
    { return tsmStatsInvalidCaches; }
  unsigned long get_stats_inadequate_security_levels() const
    { return tsmStatsInadequateSecurityLevels; }
  unsigned long get_stats_unknown_prefixes() const
    { return tsmStatsUnknownPrefixes; }
  unsigned long get_stats_invalid_prefixes() const
    { return tsmStatsInvalidPrefixes; }

 private:
  OctetStr local_engine_id;
  bool     use_prefix;

  unsigned int tsmStatsInvalidCaches;
  unsigned int tsmStatsInadequateSecurityLevels;
  unsigned int tsmStatsUnknownPrefixes;
  unsigned int tsmStatsInvalidPrefixes;
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMPv3

#endif // _SNMP_TSM_H_
