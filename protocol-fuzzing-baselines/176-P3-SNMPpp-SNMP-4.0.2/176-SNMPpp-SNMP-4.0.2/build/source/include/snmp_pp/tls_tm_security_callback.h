/*_############################################################################
  _## 
  _##  tls_tm_security_callback.h  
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

#ifndef _SNMP_TLS_TM_SECURITY_CALLBACK_H_
#define _SNMP_TLS_TM_SECURITY_CALLBACK_H_

#include <libsnmp.h>
#include "snmp_pp/config_snmp_pp.h"

#if defined(_SNMPv3) && defined(_USE_OPENSSL)

#include <openssl/x509.h>

#include <string>

#include "snmp_pp/octet.h"
#include "snmp_pp/address.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

/**
 * Abstract callback used by TLSTM (RFC 6353) to bridge the X.509
 * world to the SNMP world. The TLSTM consults a TlsTmSecurityCallback
 * once a TLS handshake completes to:
 *
 *  - derive a tmSecurityName from the peer's certificate chain,
 *  - accept/reject the peer based on application-level policy
 *    (in addition to standard X.509 path validation done by OpenSSL),
 *  - select a local certificate alias for outbound (client-mode)
 *    connections.
 *
 * Applications subclass this interface, or use the supplied
 * DefaultTlsTmSecurityCallback which implements RFC 6353 §3.1.2 style
 * mappings (fingerprint, SAN, CN, ...) configured at construction time.
 */
class DLLOPT TlsTmSecurityCallback
{
 public:
  virtual ~TlsTmSecurityCallback() {}

  /**
   * Derive the SNMP tmSecurityName from the peer's certificate chain.
   *
   * Called by TLSTM once after the handshake completes. The returned
   * OctetStr becomes the tmSecurityName carried up to TSM in the
   * TransportStateReference; an empty result indicates that no mapping
   * matched and the TLS session must be torn down.
   *
   * @param peer_chain - The peer's X.509 chain in presentation order
   *   (peer end-entity certificate first). Owned by OpenSSL — the
   *   callback must not free it.
   */
  virtual OctetStr get_security_name(STACK_OF(X509) *peer_chain) = 0;

  /**
   * Server-side validation hook. Return false to reject the client
   * after path validation has otherwise succeeded.
   */
  virtual bool is_client_certificate_accepted(X509 *peer_end_cert) = 0;

  /**
   * Client-side validation hook. Return false to reject the server.
   */
  virtual bool is_server_certificate_accepted(
                                        STACK_OF(X509) *peer_chain) = 0;

  /**
   * Optionally restrict which CAs are trusted for issuing peer certs.
   * Most implementations return true (defer to the trust store).
   */
  virtual bool is_accepted_issuer(X509 *issuer_cert) = 0;

  /**
   * Select the local certificate "alias" (i.e. a friendly name from the
   * application's PKI store) used for the outbound TLS connection to
   * @p target. Return an empty string to use the SSL_CTX's default
   * certificate.
   */
  virtual std::string get_local_certificate_alias(
                                        const Address &target) = 0;
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMPv3 && _USE_OPENSSL

#endif // _SNMP_TLS_TM_SECURITY_CALLBACK_H_
