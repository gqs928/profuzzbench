/*_############################################################################
  _## 
  _##  tls_transport_mapping.cpp  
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
#include "snmp_pp/config_snmp_pp.h"

#if defined(_SNMPv3) && defined(_USE_OPENSSL)

#include "snmp_pp/tls_transport_mapping.h"
#include "snmp_pp/usm_v3.h"   // for SNMP_SECURITY_LEVEL_* constants
#include "snmp_pp/log.h"
#include "snmp_pp/snmperrs.h"

#include <openssl/err.h>
#include <openssl/x509.h>
#include <openssl/x509v3.h>   // X509_CHECK_FLAG_* for the identity check

#include <arpa/inet.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

static const char *loggerModuleName = "snmp++.tlstm";

unsigned long long TLSTM::next_session_id = 1;

#ifdef WIN32
#define SAFE_CLOSE_SOCKET(s) ::closesocket(s)
#else
#define SAFE_CLOSE_SOCKET(s) ::close(s)
#endif

// -----------[ helpers ]------------------------------------------------------

static void log_openssl_errors(const char *prefix)
{
  unsigned long err;
  char buf[256];
  while ((err = ERR_get_error()) != 0)
  {
    ERR_error_string_n(err, buf, sizeof(buf));
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG(prefix);
    LOG(buf);
    LOG_END;
  }
}

// Parse the ASN.1 SEQUENCE header at @p buf to determine the total
// length of one SNMP message. Returns -1 on a short or malformed
// header and the total wire length otherwise.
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

// Is @p s a numerical IPv4/IPv6 literal rather than a host name? Only
// those two shapes exist here, so testing for the characters that cannot
// appear in a numerical address is enough.
static bool is_ip_literal(const std::string &s)
{
  if (s.empty()) return false;
  if (s.find(':') != std::string::npos) return true;   // IPv6
  for (size_t i = 0; i < s.size(); ++i)
    if (!isdigit((unsigned char)s[i]) && (s[i] != '.'))
      return false;
  return true;
}

// -----------[ TLSTM ]--------------------------------------------------------

// Static glue for the OpenSSL PEM passphrase callback.
static int tlstm_pem_pwd_cb(char *buf, int size, int /*rwflag*/, void *userdata)
{
  const char *p = (const char *) userdata;
  if (!p) { if (size > 0) buf[0] = 0; return 0; }
  int len = (int) strlen(p);
  if (len >= size) len = size - 1;
  memcpy(buf, p, len);
  buf[len] = 0;
  return len;
}

TLSTM::TLSTM(const TcpAddress &addr,
             const std::string &cert_file_in,
             const std::string &key_file_in,
             const std::string &ca_path_in,
             TlsTmSecurityCallback *callback)
  : listen_fd(INVALID_SOCKET),
    listen_address(addr),
    cert_file(cert_file_in),
    key_file(key_file_in),
    ca_path(ca_path_in),
    min_tls_version(0),
    verify_server_identity(true),
    security_callback(callback),
    server_ctx(0),
    client_ctx(0)
{
  // SSL_CTX creation is deferred to the first send()/recv() so that
  // set_key_passphrase() and set_min_tls_version() can be called after
  // construction. The listen socket is also opened lazily — purely
  // client deployments (e.g. consoleExamples/snmpNext.cpp) avoid the
  // socket altogether when listen_address has no port.
#if OPENSSL_VERSION_NUMBER < 0x10100000L
  SSL_library_init();
  SSL_load_error_strings();
  OpenSSL_add_all_algorithms();
#endif
}

void TLSTM::set_key_passphrase(const std::string &passphrase)
{
  key_passphrase = passphrase;
  // If SSL_CTX is already built, refresh the passphrase callback.
  if (server_ctx)
  {
    SSL_CTX_set_default_passwd_cb(server_ctx, tlstm_pem_pwd_cb);
    SSL_CTX_set_default_passwd_cb_userdata(
        server_ctx,
        key_passphrase.empty() ? 0 : (void *) key_passphrase.c_str());
  }
  if (client_ctx)
  {
    SSL_CTX_set_default_passwd_cb(client_ctx, tlstm_pem_pwd_cb);
    SSL_CTX_set_default_passwd_cb_userdata(
        client_ctx,
        key_passphrase.empty() ? 0 : (void *) key_passphrase.c_str());
  }
}

bool TLSTM::set_min_tls_version(const std::string &version)
{
#ifdef TLS1_2_VERSION
  if (version == "TLSv1.2") { min_tls_version = TLS1_2_VERSION; return true; }
#endif
#ifdef TLS1_3_VERSION
  if (version == "TLSv1.3") { min_tls_version = TLS1_3_VERSION; return true; }
#endif
  LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
  LOG("TLSTM: unknown TLS version (using default TLS 1.2)");
  LOG(version.c_str());
  LOG_END;
  return false;
}

bool TLSTM::set_trust_store_passphrase(const std::string &passphrase)
{
  if (!passphrase.empty())
  {
    LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
    LOG("TLSTM: trust-store passphrase ignored "
        "(PEM CA bundles are not encrypted); PKCS#12 truststores are "
        "not yet supported.");
    LOG_END;
  }
  return passphrase.empty();
}

int TLSTM::ensure_initialized(bool need_listen)
{
  if (!server_ctx)
  {
    server_ctx = create_ssl_ctx(true);
    if (!server_ctx) return SNMP_CLASS_TL_FAILED;
    if (!key_passphrase.empty())
    {
      SSL_CTX_set_default_passwd_cb(server_ctx, tlstm_pem_pwd_cb);
      SSL_CTX_set_default_passwd_cb_userdata(server_ctx,
          (void *) key_passphrase.c_str());
    }
  }
  if (!client_ctx)
  {
    client_ctx = create_ssl_ctx(false);
    if (!client_ctx) return SNMP_CLASS_TL_FAILED;
    if (!key_passphrase.empty())
    {
      SSL_CTX_set_default_passwd_cb(client_ctx, tlstm_pem_pwd_cb);
      SSL_CTX_set_default_passwd_cb_userdata(client_ctx,
          (void *) key_passphrase.c_str());
    }
  }
  if (need_listen && listen_fd == INVALID_SOCKET &&
      listen_address.get_port() != 0)
  {
    int domain = AF_INET;
#ifdef SNMP_PP_IPv6
    if (listen_address.get_ip_version() == Address::version_ipv6)
      domain = AF_INET6;
#endif
    listen_fd = ::socket(domain, SOCK_STREAM, 0);
    if (listen_fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;
    int one = 1;
    ::setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR,
                 (const char *)&one, sizeof(one));
    SocketAddrType ss;
    SocketLengthType ss_len = sizeof(ss);
    if (!listen_address.get_socket_address((struct sockaddr *)&ss, &ss_len) ||
        ::bind(listen_fd, (struct sockaddr *)&ss, ss_len) < 0 ||
        ::listen(listen_fd, 8) < 0)
    {
      LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
      LOG("TLSTM: bind/listen failed");
      LOG(strerror(errno));
      LOG_END;
      SAFE_CLOSE_SOCKET(listen_fd);
      listen_fd = INVALID_SOCKET;
      return SNMP_CLASS_TL_FAILED;
    }
    LOG_BEGIN(loggerModuleName, INFO_LOG | 4);
    LOG("TLSTM: listening at");
    LOG(listen_address.get_printable());
    LOG_END;
  }
  return SNMP_CLASS_SUCCESS;
}

TLSTM::~TLSTM()
{
  close();
  if (server_ctx) { SSL_CTX_free(server_ctx); server_ctx = 0; }
  if (client_ctx) { SSL_CTX_free(client_ctx); client_ctx = 0; }
}

SSL_CTX *TLSTM::create_ssl_ctx(bool server_mode) const
{
  // Use the version-flexible negotiator and constrain to TLS 1.2+
  // per RFC 6353 §11 (TLS 1.0/1.1 are deprecated).
  SSL_CTX *ctx = SSL_CTX_new(server_mode ? TLS_server_method()
                                         : TLS_client_method());
  if (!ctx)
  {
    log_openssl_errors("SSL_CTX_new");
    return 0;
  }
#ifdef SSL_OP_NO_TLSv1
  SSL_CTX_set_options(ctx, SSL_OP_NO_SSLv2 | SSL_OP_NO_SSLv3 |
                           SSL_OP_NO_TLSv1 | SSL_OP_NO_TLSv1_1);
#endif
#if defined(TLS1_2_VERSION)
  if (min_tls_version != 0)
  {
    if (SSL_CTX_set_min_proto_version(ctx, min_tls_version) != 1)
    {
      log_openssl_errors("SSL_CTX_set_min_proto_version");
      // not fatal — TLS 1.2 fallback already disallowed older versions.
    }
  }
#endif

  if (!cert_file.empty() &&
      SSL_CTX_use_certificate_chain_file(ctx, cert_file.c_str()) <= 0)
  {
    log_openssl_errors("SSL_CTX_use_certificate_chain_file");
    SSL_CTX_free(ctx);
    return 0;
  }
  if (!key_file.empty() &&
      SSL_CTX_use_PrivateKey_file(ctx, key_file.c_str(),
                                  SSL_FILETYPE_PEM) <= 0)
  {
    log_openssl_errors("SSL_CTX_use_PrivateKey_file");
    SSL_CTX_free(ctx);
    return 0;
  }

  if (!ca_path.empty())
  {
    // Heuristic: treat trailing '/' as directory; otherwise as bundle.
    const char *cafile = 0, *capath = 0;
    if (!ca_path.empty() && ca_path[ca_path.size() - 1] == '/')
      capath = ca_path.c_str();
    else
      cafile = ca_path.c_str();
    if (!SSL_CTX_load_verify_locations(ctx, cafile, capath))
    {
      log_openssl_errors("SSL_CTX_load_verify_locations");
      SSL_CTX_free(ctx);
      return 0;
    }
  }
  else
  {
    SSL_CTX_set_default_verify_paths(ctx);
  }

  // Mutual authentication: both ends present a certificate.
  SSL_CTX_set_verify(ctx,
                     SSL_VERIFY_PEER | SSL_VERIFY_FAIL_IF_NO_PEER_CERT,
                     /*verify_callback=*/0);

  return ctx;
}

int TLSTM::apply_server_identity(SSL *ssl, const Address &target) const
{
  if (!verify_server_identity)
  {
    LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
    LOG("TLSTM: server certificate identity check is disabled — any "
        "certificate the trust store validates is accepted for this peer");
    LOG_END;
    return SNMP_CLASS_SUCCESS;
  }

  std::string identity = server_identity;
  if (identity.empty())
  {
    /* No snmpTlstmAddrServerIdentity configured: require the certificate
       to carry the address we are connecting to. Deliberately not derived
       from a reverse DNS lookup of that address - a PTR record is not
       controlled by the peer's CA and must never decide an identity. */
    IpAddress ip;
    ip = target;
    if (!ip.valid())
    {
      LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
      LOG("TLSTM: cannot determine the expected server identity of");
      LOG(target.get_printable());
      LOG_END;
      return SNMP_CLASS_TL_FAILED;
    }
    identity = ip.IpAddress::get_printable();

    // Strip an IPv6 scope suffix, it is not part of the address to match.
    const size_t scope = identity.find('%');
    if (scope != std::string::npos)
      identity.erase(scope);
  }

#if OPENSSL_VERSION_NUMBER >= 0x10002000L
  X509_VERIFY_PARAM *param = SSL_get0_param(ssl);
  if (!param)
  {
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TLSTM: no X509_VERIFY_PARAM available for identity check");
    LOG_END;
    return SNMP_CLASS_TL_FAILED;
  }

  int ok;
  if (is_ip_literal(identity))
  {
    // RFC 6353 §5.3.1: match the iPAddress subjectAltName.
    ok = X509_VERIFY_PARAM_set1_ip_asc(param, identity.c_str());
  }
  else
  {
    /* RFC 6353 §5.3.1: match the dNSName subjectAltName, allowing a
       left-most label wildcard only. OpenSSL falls back to the subject
       common name when the certificate has no dNSName at all. */
    X509_VERIFY_PARAM_set_hostflags(param,
                                    X509_CHECK_FLAG_NO_PARTIAL_WILDCARDS);
    ok = X509_VERIFY_PARAM_set1_host(param, identity.c_str(), 0);
  }

  if (ok != 1)
  {
    log_openssl_errors("X509_VERIFY_PARAM_set1_host/ip");
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TLSTM: could not install the expected server identity");
    LOG(identity.c_str());
    LOG_END;
    return SNMP_CLASS_TL_FAILED;
  }

  LOG_BEGIN(loggerModuleName, INFO_LOG | 4);
  LOG("TLSTM: server certificate has to prove the identity");
  LOG(identity.c_str());
  LOG_END;

  return SNMP_CLASS_SUCCESS;
#else
  LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
  LOG("TLSTM: OpenSSL is too old to verify the server identity, refusing "
      "to connect (rebuild against OpenSSL 1.0.2 or newer, or call "
      "set_verify_server_identity(false) to accept the risk)");
  LOG_END;
  return SNMP_CLASS_TL_FAILED;
#endif
}

int TLSTM::finish_handshake(Session &s, bool server_mode) const
{
  if (!security_callback)
  {
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TLSTM: no TlsTmSecurityCallback configured — rejecting peer");
    LOG_END;
    return SNMP_CLASS_TL_FAILED;
  }

  STACK_OF(X509) *chain = SSL_get_peer_cert_chain(s.ssl);
  X509 *peer = SSL_get_peer_certificate(s.ssl);

  if (!chain || !peer)
  {
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TLSTM: peer did not present a certificate");
    LOG_END;
    if (peer) X509_free(peer);
    return SNMP_CLASS_TL_FAILED;
  }

  /* TlsTmSecurityCallback expects the peer's end-entity certificate first,
     but on the server side SSL_get_peer_cert_chain() omits the client's own
     certificate - it only returns the chain the client sent along with it.
     Passing that stack straight through would have the callback derive the
     tmSecurityName from a CA certificate instead of the client's. Build a
     stack with the leaf in front for that case. The stack holds borrowed
     references, so it is released with sk_X509_free(). */
  STACK_OF(X509) *peer_chain = chain;
  STACK_OF(X509) *owned_chain = 0;

  if (server_mode)
  {
    owned_chain = sk_X509_new_null();
    if (!owned_chain || !sk_X509_push(owned_chain, peer))
    {
      LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
      LOG("TLSTM: out of memory building the peer certificate chain");
      LOG_END;
      if (owned_chain) sk_X509_free(owned_chain);
      X509_free(peer);
      return SNMP_CLASS_TL_FAILED;
    }
    for (int i = 0; i < sk_X509_num(chain); ++i)
      sk_X509_push(owned_chain, sk_X509_value(chain, i));
    peer_chain = owned_chain;
  }

  if (server_mode)
  {
    if (!security_callback->is_client_certificate_accepted(peer))
    {
      LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
      LOG("TLSTM: client certificate rejected by callback");
      LOG_END;
      if (owned_chain) sk_X509_free(owned_chain);
      X509_free(peer);
      return SNMP_CLASS_TL_FAILED;
    }
  }
  else
  {
    if (!security_callback->is_server_certificate_accepted(peer_chain))
    {
      LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
      LOG("TLSTM: server certificate rejected by callback");
      LOG_END;
      if (owned_chain) sk_X509_free(owned_chain);
      X509_free(peer);
      return SNMP_CLASS_TL_FAILED;
    }
  }

  OctetStr secname = security_callback->get_security_name(peer_chain);

  if (owned_chain) sk_X509_free(owned_chain);
  X509_free(peer);

  if (secname.len() == 0)
  {
    LOG_BEGIN(loggerModuleName, WARNING_LOG | 1);
    LOG("TLSTM: no tmSecurityName mapped for peer certificate");
    LOG_END;
    return SNMP_CLASS_TL_FAILED;
  }

  s.tm_state_ref.transport = const_cast<TLSTM *>(this);
  s.tm_state_ref.security_name = secname;
  s.tm_state_ref.transport_security_level = SNMP_SECURITY_LEVEL_AUTH_PRIV;
  s.tm_state_ref.transport_security_valid = true;
  s.tm_state_ref.session_id = s.session_id;

  LOG_BEGIN(loggerModuleName, INFO_LOG | 3);
  LOG("TLSTM: TLS session established (securityName) (session)");
  LOG(secname.get_printable());
  LOG((int) s.session_id);
  LOG_END;

  return SNMP_CLASS_SUCCESS;
}

int TLSTM::close()
{
  if (inbound.ssl)
  {
    SSL_shutdown(inbound.ssl);
    SSL_free(inbound.ssl);
    inbound.ssl = 0;
  }
  if (inbound.fd != INVALID_SOCKET)
  {
    SAFE_CLOSE_SOCKET(inbound.fd);
    inbound.fd = INVALID_SOCKET;
  }
  if (outbound.ssl)
  {
    SSL_shutdown(outbound.ssl);
    SSL_free(outbound.ssl);
    outbound.ssl = 0;
  }
  if (outbound.fd != INVALID_SOCKET)
  {
    SAFE_CLOSE_SOCKET(outbound.fd);
    outbound.fd = INVALID_SOCKET;
  }
  if (listen_fd != INVALID_SOCKET)
  {
    SAFE_CLOSE_SOCKET(listen_fd);
    listen_fd = INVALID_SOCKET;
  }
  return SNMP_CLASS_SUCCESS;
}

// -----------[ send (no tmStateRef) ]----------------------------------------

int TLSTM::send(const Address &address,
                const unsigned char *message,
                const unsigned int length)
{
  return send(address, message, length, /*tmStateRef=*/0);
}

int TLSTM::connect(const Address &target)
{
  if (ensure_initialized(/*need_listen=*/false) != SNMP_CLASS_SUCCESS)
    return SNMP_CLASS_TL_FAILED;

  // Tear down any existing outbound session first.
  if (outbound.ssl) { SSL_shutdown(outbound.ssl); SSL_free(outbound.ssl); outbound.ssl = 0; }
  if (outbound.fd != INVALID_SOCKET) { SAFE_CLOSE_SOCKET(outbound.fd); outbound.fd = INVALID_SOCKET; }

  SocketAddrType target_ss;
  SocketLengthType target_len = sizeof(target_ss);
  if (!const_cast<Address&>(target).get_socket_address(
                            (struct sockaddr *)&target_ss, &target_len))
    return SNMP_CLASS_INVALID_ADDRESS;

  int domain = ((struct sockaddr *)&target_ss)->sa_family;
  outbound.fd = ::socket(domain, SOCK_STREAM, 0);
  if (outbound.fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;

  if (::connect(outbound.fd, (struct sockaddr *)&target_ss, target_len) < 0)
  {
    LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
    LOG("TLSTM: connect failed");
    LOG(strerror(errno));
    LOG_END;
    SAFE_CLOSE_SOCKET(outbound.fd);
    outbound.fd = INVALID_SOCKET;
    return SNMP_CLASS_TL_FAILED;
  }

  outbound.ssl = SSL_new(client_ctx);
  if (!outbound.ssl)
  {
    log_openssl_errors("SSL_new");
    SAFE_CLOSE_SOCKET(outbound.fd); outbound.fd = INVALID_SOCKET;
    return SNMP_CLASS_TL_FAILED;
  }
  SSL_set_fd(outbound.ssl, (int) outbound.fd);

  /* Install the expected server identity before the handshake so that
     OpenSSL enforces it as part of path validation. Without it, any host
     holding a certificate from a trusted CA could impersonate any agent
     (CWE-297, RFC 6353 §5.3.1). */
  if (apply_server_identity(outbound.ssl, target) != SNMP_CLASS_SUCCESS)
  {
    SSL_free(outbound.ssl); outbound.ssl = 0;
    SAFE_CLOSE_SOCKET(outbound.fd); outbound.fd = INVALID_SOCKET;
    return SNMP_CLASS_TL_FAILED;
  }

  if (SSL_connect(outbound.ssl) <= 0)
  {
    log_openssl_errors("SSL_connect");

    const long verify_result = SSL_get_verify_result(outbound.ssl);
    if (verify_result != X509_V_OK)
    {
      LOG_BEGIN(loggerModuleName, ERROR_LOG | 1);
      LOG("TLSTM: server certificate rejected (reason) (code)");
      LOG(X509_verify_cert_error_string(verify_result));
      LOG((int)verify_result);
      LOG_END;
    }

    SSL_free(outbound.ssl); outbound.ssl = 0;
    SAFE_CLOSE_SOCKET(outbound.fd); outbound.fd = INVALID_SOCKET;
    return SNMP_CLASS_TL_FAILED;
  }
  outbound.session_id = next_session_id++;
  outbound.tm_state_ref.address = GenAddress(target);
  if (finish_handshake(outbound, /*server_mode=*/false) != SNMP_CLASS_SUCCESS)
  {
    SSL_shutdown(outbound.ssl); SSL_free(outbound.ssl); outbound.ssl = 0;
    SAFE_CLOSE_SOCKET(outbound.fd); outbound.fd = INVALID_SOCKET;
    return SNMP_CLASS_TL_FAILED;
  }

  // After the handshake completes, switch the socket to non-blocking so
  // that SSL_read() in the snmp event loop returns SSL_ERROR_WANT_READ
  // immediately when no full record is available instead of blocking the
  // whole receive thread.
#ifndef WIN32
  int flags = fcntl(outbound.fd, F_GETFL, 0);
  if (flags >= 0)
    fcntl(outbound.fd, F_SETFL, flags | O_NONBLOCK);
#endif
  return SNMP_CLASS_SUCCESS;
}

int TLSTM::send(const Address &address,
                const unsigned char *message,
                const unsigned int length,
                TransportStateReference *tmStateRef)
{
  if (ensure_initialized(/*need_listen=*/false) != SNMP_CLASS_SUCCESS)
    return SNMP_CLASS_TL_FAILED;

  // Response path: if we have an inbound session matching the
  // tmStateRef's session id, use it. Otherwise, open (or reuse) an
  // outbound session.
  Session *s = 0;
  if (tmStateRef && tmStateRef->session_id != 0 &&
      inbound.ssl && tmStateRef->session_id == inbound.session_id)
  {
    s = &inbound;
  }
  else if (outbound.ssl)
  {
    // Reuse the existing outbound connection (e.g. opened via
    // an explicit connect() call before send_raw_data ran).
    s = &outbound;
  }
  else
  {
    int rc = connect(address);
    if (rc != SNMP_CLASS_SUCCESS) return rc;
    s = &outbound;
  }

  int written = SSL_write(s->ssl, message, (int) length);
  if (written <= 0)
  {
    log_openssl_errors("SSL_write");
    return SNMP_CLASS_TL_FAILED;
  }
  return SNMP_CLASS_SUCCESS;
}

// -----------[ recv (no tmStateRef) ]----------------------------------------

int TLSTM::recv(Address &address,
                unsigned char *message,
                unsigned int &length,
                const unsigned int max_length)
{
  return recv(address, message, length, max_length, /*tmStateRef=*/0);
}

int TLSTM::recv(Address &address,
                unsigned char *message,
                unsigned int &length,
                const unsigned int max_length,
                TransportStateReference *tmStateRef)
{
  // Client-mode: when an outbound TLS session is active, the response
  // is expected on it. The socket is non-blocking after the handshake
  // (see TLSTM::connect()) so we treat SSL_ERROR_WANT_READ /
  // WANT_WRITE / EAGAIN as "no data yet" and return TL_FAILED without
  // closing the session — the event loop will poll again and the
  // snmp++ retry layer will time out as configured.
  if (outbound.ssl)
  {
    address = outbound.tm_state_ref.address;

    unsigned int collected = 0;
    while (collected < max_length)
    {
      int n = SSL_read(outbound.ssl, message + collected,
                       (int)(max_length - collected));
      if (n <= 0)
      {
        int ssl_err = SSL_get_error(outbound.ssl, n);
        if (ssl_err == SSL_ERROR_WANT_READ ||
            ssl_err == SSL_ERROR_WANT_WRITE)
        {
          // Partial read so far; let the caller try again later.
          if (collected == 0)
            return SNMP_CLASS_TL_FAILED;
          // We have a partial SNMP message — fall through and break,
          // but for a non-completed frame we have nothing usable.
          return SNMP_CLASS_TL_FAILED;
        }
        // Fatal: tear down the session.
        log_openssl_errors("SSL_read");
        SSL_shutdown(outbound.ssl); SSL_free(outbound.ssl); outbound.ssl = 0;
        SAFE_CLOSE_SOCKET(outbound.fd); outbound.fd = INVALID_SOCKET;
        return SNMP_CLASS_TL_FAILED;
      }
      collected += (unsigned int) n;

      int total = parse_ber_sequence_total_length(message, (int) collected);
      if (total > 0 && (unsigned int) total <= collected)
      {
        length = (unsigned int) total;
        if (tmStateRef) *tmStateRef = outbound.tm_state_ref;
        return SNMP_CLASS_SUCCESS;
      }
      if (total > 0 && (unsigned int) total > max_length)
        return SNMP_CLASS_ERROR;
    }
    return SNMP_CLASS_ERROR;
  }

  if (ensure_initialized(/*need_listen=*/true) != SNMP_CLASS_SUCCESS)
    return SNMP_CLASS_TL_FAILED;

  // Server-mode: accept one connection then read a full SNMP message.
  if (!inbound.ssl)
  {
    if (listen_fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;
    SocketAddrType peer;
    SocketLengthType peer_len = sizeof(peer);
    inbound.fd = ::accept(listen_fd, (struct sockaddr *)&peer, &peer_len);
    if (inbound.fd == INVALID_SOCKET) return SNMP_CLASS_TL_FAILED;

    // Record peer address for the caller.
    if (((struct sockaddr *)&peer)->sa_family == AF_INET)
    {
      TcpAddress a(inet_ntoa(((sockaddr_in &)peer).sin_addr));
      a.set_port(ntohs(((sockaddr_in &)peer).sin_port));
      address = a;
      inbound.tm_state_ref.address = a;
    }
#ifdef SNMP_PP_IPv6
    else if (((struct sockaddr *)&peer)->sa_family == AF_INET6)
    {
      char tmp[INET6_ADDRSTRLEN + 1];
      inet_ntop(AF_INET6, &((sockaddr_in6 &)peer).sin6_addr,
                tmp, INET6_ADDRSTRLEN);
      TcpAddress a(tmp);
      a.set_port(ntohs(((sockaddr_in6 &)peer).sin6_port));
      address = a;
      inbound.tm_state_ref.address = a;
    }
#endif

    inbound.ssl = SSL_new(server_ctx);
    if (!inbound.ssl)
    {
      log_openssl_errors("SSL_new");
      SAFE_CLOSE_SOCKET(inbound.fd); inbound.fd = INVALID_SOCKET;
      return SNMP_CLASS_TL_FAILED;
    }
    SSL_set_fd(inbound.ssl, (int) inbound.fd);
    if (SSL_accept(inbound.ssl) <= 0)
    {
      log_openssl_errors("SSL_accept");
      SSL_free(inbound.ssl); inbound.ssl = 0;
      SAFE_CLOSE_SOCKET(inbound.fd); inbound.fd = INVALID_SOCKET;
      return SNMP_CLASS_TL_FAILED;
    }
    inbound.session_id = next_session_id++;
    if (finish_handshake(inbound, /*server_mode=*/true) != SNMP_CLASS_SUCCESS)
    {
      SSL_shutdown(inbound.ssl); SSL_free(inbound.ssl); inbound.ssl = 0;
      SAFE_CLOSE_SOCKET(inbound.fd); inbound.fd = INVALID_SOCKET;
      return SNMP_CLASS_TL_FAILED;
    }
  }

  // Read one full ASN.1 SEQUENCE.
  unsigned int collected = 0;
  while (collected < max_length)
  {
    int n = SSL_read(inbound.ssl, message + collected,
                     (int)(max_length - collected));
    if (n <= 0)
    {
      log_openssl_errors("SSL_read");
      // Tear down the inbound session; next recv() will re-accept.
      SSL_shutdown(inbound.ssl); SSL_free(inbound.ssl); inbound.ssl = 0;
      SAFE_CLOSE_SOCKET(inbound.fd); inbound.fd = INVALID_SOCKET;
      return SNMP_CLASS_TL_FAILED;
    }
    collected += (unsigned int) n;

    int total = parse_ber_sequence_total_length(message, (int) collected);
    if (total > 0 && (unsigned int) total <= collected)
    {
      length = (unsigned int) total;
      if (tmStateRef) *tmStateRef = inbound.tm_state_ref;
      return SNMP_CLASS_SUCCESS;
    }
    if (total > 0 && (unsigned int) total > max_length)
      return SNMP_CLASS_ERROR;
  }
  return SNMP_CLASS_ERROR;
}

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMPv3 && _USE_OPENSSL
