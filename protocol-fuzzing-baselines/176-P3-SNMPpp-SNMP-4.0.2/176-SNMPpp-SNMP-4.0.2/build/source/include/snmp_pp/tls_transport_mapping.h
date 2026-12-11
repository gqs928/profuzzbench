/*_############################################################################
  _## 
  _##  tls_transport_mapping.h  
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

#ifndef _SNMP_TLS_TRANSPORT_MAPPING_H_
#define _SNMP_TLS_TRANSPORT_MAPPING_H_

#include <libsnmp.h>
#include "snmp_pp/config_snmp_pp.h"

#if defined(_SNMPv3) && defined(_USE_OPENSSL)

#include <openssl/ssl.h>

#include <string>

#include "snmp_pp/transport_mapping.h"
#include "snmp_pp/uxsnmp.h"
#include "snmp_pp/tls_tm_security_callback.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

/**
 * TLS Transport Model (TLSTM) per RFC 6353.
 *
 * Carries SNMP messages over TLS-protected TCP streams. Used in
 * combination with the Transport Security Model (TSM, see tsm.h):
 * the TLSTM populates a TransportStateReference from the peer's
 * X.509 certificate (via a TlsTmSecurityCallback), and TSM lifts
 * that information into the SNMPv3 security layer.
 *
 * The current implementation is intentionally minimal: it maintains
 * at most one outbound and one inbound TLS connection at a time, and
 * frames SNMP messages by parsing the ASN.1 SEQUENCE header to
 * determine the byte length. That is enough to interoperate one-on-one
 * with another snmp++ or SNMP4J endpoint; a connection pool / session
 * cache is a natural follow-up.
 *
 * @note this class is only available when snmp++ is built with OpenSSL.
 */
class DLLOPT TLSTM : public TransportMapping
{
 public:
  /**
   * Construct a TLSTM bound to @p listen_addr.
   *
   * The constructor builds OpenSSL SSL_CTX instances for both the
   * server (TLS_accept) and client (TLS_connect) roles and loads the
   * provided certificate/key/CA store. On any setup error, get_socket()
   * returns INVALID_SOCKET.
   *
   * @param listen_addr - The local address+port to listen on.
   * @param cert_file - PEM file holding the local certificate (and
   *   optionally intermediates).
   * @param key_file - PEM file holding the private key matching
   *   @p cert_file.
   * @param ca_path - Trusted CA store. May be a file (PEM bundle) or a
   *   directory. Pass an empty string to load the OpenSSL defaults.
   * @param callback - Required: maps the peer's certificate chain to a
   *   tmSecurityName. Ownership stays with the caller; must outlive
   *   the TLSTM.
   */
  TLSTM(const TcpAddress &listen_addr,
        const std::string &cert_file,
        const std::string &key_file,
        const std::string &ca_path,
        TlsTmSecurityCallback *callback);

  virtual ~TLSTM();

  /**
   * Set the passphrase used to decrypt an encrypted PEM private key.
   * Must be called before the first send()/recv() so the SSL_CTX can
   * load the key. Passing an empty string disables the passphrase
   * callback.
   *
   * @param passphrase - The passphrase (max 1023 chars; longer
   *   passphrases are truncated).
   */
  void set_key_passphrase(const std::string &passphrase);

  /**
   * Set the minimum acceptable TLS protocol version. Recognized
   * values:
   *  - "TLSv1.2" (default)
   *  - "TLSv1.3"
   * Older versions are unconditionally disabled per RFC 6353 §11.
   *
   * @return true if @p version was recognized.
   */
  bool set_min_tls_version(const std::string &version);

  /**
   * Optionally trust a passphrase for the truststore (kept for parity
   * with the Java keystore/truststore CLI). PEM CA bundles do not need
   * a passphrase; PKCS#12 truststores would, but those are out of
   * scope of the current implementation.
   *
   * @return true if @p passphrase is empty (a non-empty value emits a
   *   warning and is otherwise ignored).
   */
  bool set_trust_store_passphrase(const std::string &passphrase);

  /**
   * Set the identity the (D)TLS server has to prove with its certificate,
   * i.e. the snmpTlstmAddrServerIdentity of RFC 6353 §5.3.1.
   *
   * The value is matched against the dNSName subject alternative names of
   * the server certificate (with left-most label wildcards, falling back
   * to the subject common name) if it is a host name, and against the
   * iPAddress subject alternative names if it is a numerical address.
   *
   * Pass an empty string (the default) to have the numerical address of
   * the target verified instead. Set the identity deliberately whenever
   * the peer certificate names the agent by DNS name rather than by
   * address, because the address a target is configured with cannot tell
   * us which name the peer is expected to present.
   *
   * @param identity - Expected host name or numerical address
   */
  void set_server_identity(const std::string &identity)
    { server_identity = identity; }

  const std::string &get_server_identity() const { return server_identity; }

  /**
   * Enable or disable the RFC 6353 §5.3.1 identity check of the server
   * certificate for outbound connections. Enabled by default.
   *
   * With the check disabled, any certificate that the configured trust
   * store validates is accepted for any target, so any host holding a
   * certificate from a trusted CA can impersonate any agent (CWE-297).
   * Only disable it when the TlsTmSecurityCallback pins the server
   * certificate itself - RFC 6353 lets such a pin replace the identity
   * comparison.
   *
   * @param verify - false to skip the identity check
   */
  void set_verify_server_identity(const bool verify)
    { verify_server_identity = verify; }

  bool get_verify_server_identity() const { return verify_server_identity; }

  /**
   * Eagerly establish the outbound TLS session to @p target. Useful
   * when the application wants the socket to be observable via
   * get_socket() before sending the first request. If a previous
   * outbound session is open, it is shut down first.
   */
  int connect(const Address &target);

  /**
   * Eagerly open the server listen socket (building the server SSL_CTX as a
   * side effect). Call this after set_key_passphrase() /
   * set_min_tls_version() and before entering a select()/poll() based event
   * loop, so that get_socket() returns the listening socket and the loop can
   * watch it for incoming connections. Without this, the listen socket is
   * only created on the first recv(), which a socket-driven event loop would
   * never call because get_socket() returns INVALID_SOCKET until then.
   *
   * @return SNMP_CLASS_SUCCESS if the listen socket is open.
   */
  int open_listen() { return ensure_initialized(true); }

  // ---- TransportMapping interface --------------------------------------

  virtual const Address &get_address() const { return listen_address; }

  virtual int send(const Address &address,
                   const unsigned char *message,
                   const unsigned int length);

  virtual int recv(Address &address,
                   unsigned char *message,
                   unsigned int &length,
                   const unsigned int max_length);

  virtual int send(const Address &address,
                   const unsigned char *message,
                   const unsigned int length,
                   TransportStateReference *tmStateRef);

  virtual int recv(Address &address,
                   unsigned char *message,
                   unsigned int &length,
                   const unsigned int max_length,
                   TransportStateReference *tmStateRef);

  virtual int close();

  virtual Address::addr_type get_addr_type() const { return Address::type_tls; }

  virtual TransportMapping *clone() const
    {
      TLSTM *copy = new TLSTM(listen_address, cert_file, key_file, ca_path,
                              security_callback);
      // Carry over the settings that are not constructor arguments, so a
      // clone is never configured less strictly than its origin.
      copy->key_passphrase        = key_passphrase;
      copy->min_tls_version       = min_tls_version;
      copy->server_identity       = server_identity;
      copy->verify_server_identity = verify_server_identity;
      return copy;
    }

  virtual bool is_secure_transport() const { return true; }

  /// Returns the active outbound TLS session socket if one is open,
  /// otherwise the listening socket. This lets a single TLSTM serve
  /// both client and server roles within the existing snmp++ event
  /// loop, which looks up transports by socket handle.
  virtual SnmpSocket get_socket() const
    { return outbound.fd != INVALID_SOCKET ? outbound.fd : listen_fd; }

  // ---- TLSTM accessors -------------------------------------------------

  TlsTmSecurityCallback *get_security_callback() const
    { return security_callback; }

  void set_security_callback(TlsTmSecurityCallback *cb)
    { security_callback = cb; }

 protected:
  /// One side of an active TLS session (either inbound or outbound).
  struct Session
  {
    Session()
      : fd(INVALID_SOCKET), ssl(0), session_id(0) {}
    SnmpSocket fd;
    SSL *ssl;
    TransportStateReference tm_state_ref;
    unsigned long long session_id;
  };

  /// Load cert/key/CA into a freshly created SSL_CTX. Returns NULL on
  /// failure (and logs the OpenSSL error stack).
  SSL_CTX *create_ssl_ctx(bool server_mode) const;

  /// Lazily build server_ctx, client_ctx and (optionally) listen_fd.
  /// Returns SNMP_CLASS_SUCCESS on success. Safe to call repeatedly.
  int ensure_initialized(bool need_listen);

  /// Run callbacks + populate @p tm_state_ref from the peer chain.
  /// Returns SNMP_CLASS_SUCCESS on accept, otherwise an error code.
  int finish_handshake(Session &s, bool server_mode) const;

  /// Require the server certificate of @p ssl to name @p target (or the
  /// configured server_identity) per RFC 6353 §5.3.1, so that the check
  /// happens as part of the handshake's path validation. Must be called
  /// before SSL_connect(). Returns SNMP_CLASS_SUCCESS if the expected
  /// identity could be installed.
  int apply_server_identity(SSL *ssl, const Address &target) const;

  /// Bound listening socket (server role). INVALID_SOCKET if listen()
  /// was never called or close() has been called.
  SnmpSocket listen_fd;

  TcpAddress  listen_address;
  std::string cert_file;
  std::string key_file;
  std::string ca_path;
  std::string key_passphrase;
  int         min_tls_version;   // SSL3_VERSION-style; 0 = leave default

  /// Expected snmpTlstmAddrServerIdentity, empty = use the target address
  std::string server_identity;
  /// Perform the RFC 6353 §5.3.1 identity check of the server certificate
  bool        verify_server_identity;

  TlsTmSecurityCallback *security_callback;  // not owned

  SSL_CTX *server_ctx;
  SSL_CTX *client_ctx;

  /// At most one active inbound (server-mode) session.
  Session inbound;

  /// At most one active outbound (client-mode) session.
  Session outbound;

  /// Monotonic per-process counter for synthesizing session ids when
  /// OpenSSL doesn't supply one (very unusual, but cheap insurance).
  static unsigned long long next_session_id;
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMPv3 && _USE_OPENSSL

#endif // _SNMP_TLS_TRANSPORT_MAPPING_H_
