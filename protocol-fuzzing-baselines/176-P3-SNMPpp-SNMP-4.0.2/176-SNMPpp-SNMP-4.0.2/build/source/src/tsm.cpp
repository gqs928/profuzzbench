/*_############################################################################
  _## 
  _##  tsm.cpp  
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

#ifdef _SNMPv3

#include "snmp_pp/tsm.h"
#include "snmp_pp/v3.h"
#include "snmp_pp/mp_v3.h"
#include "snmp_pp/usm_v3.h"    // for SNMPv3_USM_* return codes shared with MP
#include "snmp_pp/asn1.h"
#include "snmp_pp/log.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {

#endif

static const char *loggerModuleName = "snmp++.tsm";

TSM::TSM(const OctetStr &local_engine_id_in, bool use_prefix_in)
    : local_engine_id(local_engine_id_in),
      use_prefix(use_prefix_in),
      tsmStatsInvalidCaches(0),
      tsmStatsInadequateSecurityLevels(0),
      tsmStatsUnknownPrefixes(0),
      tsmStatsInvalidPrefixes(0) {
}

TSM::~TSM() {
}

SecurityStateReference *TSM::get_new_security_state_reference() {
    return new TsmSecurityStateReference();
}

void TSM::delete_security_state_reference(SecurityStateReference *ssr) {
    delete ssr;
}

// Map a numeric Address::addr_type to the TSM transport-domain prefix
// of RFC 5591 §3.1.2 (snmpTLSAddress etc. — only the textual prefix).
// For unknown / non-secure transports the empty string is returned.
static const char *transport_domain_prefix(Address::addr_type t) {
    switch (t) {
        // Address::type_tls is added by tls_transport_mapping.h once that
        // class lands; until then this is a no-op for known types.
        default:
            return "";
    }
}

int TSM::process_msg(
    int /*maxMessageSize*/,
    unsigned char *securityParameters,
    int securityParametersLength,
    int /*securityParametersPosition*/,
    long int securityLevel,
    unsigned char * /*wholeMsg*/,
    int /*wholeMsgLength*/,
    unsigned char *msgData,
    int msgDataLength,
    OctetStr &security_engine_id,
    OctetStr &security_name,
    unsigned char *scopedPDU,
    int *scopedPDULength,
    long *maxSizeResponseScopedPDU,
    SecurityStateReference *securityStateReference,
    const Address & /*fromAddress*/,
    const TransportStateReference *tmStateReference) {
    // RFC 5591 §4.2.1 step 1: a usable tmStateReference must be present.
    if (!tmStateReference || !tmStateReference->transport_security_valid) {
        debugprintf(0, "tsm: missing or invalid tmStateReference");
        if (tsmStatsInvalidCaches != 0xFFFFFFFFu) tsmStatsInvalidCaches++;
        return SNMPv3_MP_INVALID_MESSAGE;
    }

    /* A tmStateReference without a tmSecurityName carries no identity, so
     the message must not be dispatched: its securityName would end up
     empty while its securityLevel claims authPriv, which is what access
     control is checked against. TLSTM already refuses a peer it cannot map
     to a tmSecurityName, so this guards the other transports and the
     use_prefix path below against a NULL identity. */
    if (tmStateReference->security_name.len() == 0) {
        debugprintf(0, "tsm: tmStateReference without tmSecurityName");
        if (tsmStatsInvalidCaches != 0xFFFFFFFFu) tsmStatsInvalidCaches++;
        return SNMPv3_MP_INVALID_MESSAGE;
    }

    // RFC 5591 §4.2.1 step 4: requested level <= transport-provided level.
    if (securityLevel > tmStateReference->transport_security_level) {
        debugprintf(0, "tsm: requested security level (%d) exceeds transport "
                    "security level (%d)",
                    (int) securityLevel,
                    tmStateReference->transport_security_level);
        if (tsmStatsInadequateSecurityLevels != 0xFFFFFFFFu)
            tsmStatsInadequateSecurityLevels++;
        return SNMPv3_USM_UNSUPPORTED_SECURITY_LEVEL;
    }

    // Parse the msgSecurityParameters. RFC 5591 §4 requires it to be an
    // empty OCTET STRING. We accept any value here (no security data is
    // conveyed at the SNMP layer) but still validate the BER framing if
    // bytes are present.
    if (securityParametersLength > 0) {
        unsigned char type;
        unsigned char tmp[2];
        int tmp_len = 0;
        unsigned char *p = asn_parse_string(securityParameters,
                                            &securityParametersLength,
                                            &type, tmp, &tmp_len);
        if (!p || type != (ASN_UNI_PRIM | ASN_OCTET_STR) || tmp_len != 0) {
            debugprintf(0, "tsm: malformed msgSecurityParameters");
            if (tsmStatsInvalidPrefixes != 0xFFFFFFFFu) tsmStatsInvalidPrefixes++;
            return SNMPv3_MP_PARSE_ERROR;
        }
    }

    // Apply RFC 5591 §5.2 securityName derivation: optionally prepend a
    // transport-domain prefix.
    if (use_prefix) {
        const char *prefix = transport_domain_prefix(
            tmStateReference->address.get_type());
        if (prefix && *prefix) {
            OctetStr s(prefix);
            s += ":";
            s += tmStateReference->security_name;
            security_name = s;
        } else {
            // RFC 5591 §5.2: unknown prefix is an error when usePrefix is on.
            if (tsmStatsUnknownPrefixes != 0xFFFFFFFFu) tsmStatsUnknownPrefixes++;
            return SNMPv3_MP_INVALID_MESSAGE;
        }
    } else {
        security_name = tmStateReference->security_name;
    }

    // TSM has no authoritative engine id. Report the local engine id so
    // mp_v3 has a non-empty value to log (mp_v3 only enforces a non-empty
    // value when the model is USM).
    security_engine_id = local_engine_id;

    // For TSM the scopedPDU was carried in msgData in plain. Copy it
    // through to the caller's output buffer.
    if (*scopedPDULength < msgDataLength) {
        debugprintf(0, "tsm: scopedPDU buffer too small (%d < %d)",
                    *scopedPDULength, msgDataLength);
        return SNMPv3_MP_PARSE_ERROR;
    }
    memcpy(scopedPDU, msgData, msgDataLength);
    *scopedPDULength = msgDataLength;

    // Max response size: total max minus the v3 header/wrapping overhead.
    // We use a conservative 32-byte estimate matching SNMP4J. mp_v3
    // already capped maxMessageSize to MAX_SNMP_PACKET upstream.
    *maxSizeResponseScopedPDU = msgDataLength + 64;

    // Cache the TransportStateReference for response delivery.
    if (securityStateReference) {
        TsmSecurityStateReference *ssr =
                static_cast<TsmSecurityStateReference *>(securityStateReference);
        ssr->tm_state_reference = *tmStateReference;
        ssr->tm_state_reference.same_security_for_response = true;
    }

    LOG_BEGIN(loggerModuleName, INFO_LOG | 4);
    LOG("tsm: incoming message processed (securityName) (level)");
    LOG(security_name.get_printable());
    LOG((int) securityLevel);
    LOG_END;

    return SNMPv3_USM_OK;
}

int TSM::generate_msg(
    unsigned char *globalData,
    int globalDataLength,
    int maxMessageSize,
    const OctetStr & /*securityEngineID*/,
    const OctetStr & /*securityName*/,
    int /*securityLevel*/,
    unsigned char *scopedPDU,
    int scopedPDULength,
    SecurityStateReference *securityStateReference,
    unsigned char *wholeMsg,
    int *wholeMsgLength,
    const TransportStateReference * /*tmStateReference*/) {
    // The caller passes a non-null securityStateReference on the response
    // path; on the request path it is null. Either way, TSM puts no
    // payload in msgSecurityParameters: it is an empty OCTET STRING.
    if (securityStateReference) {
        // Response path: take ownership and discard. The cached
        // TransportStateReference would be used by the outbound transport
        // layer (not by TSM itself).
        delete securityStateReference;
    }

    Buffer<unsigned char> buf(MAX_SNMP_PACKET);
    unsigned char *bufPtr = buf.get_ptr();
    if (!bufPtr) return SNMPv3_USM_ERROR;

    int length = maxMessageSize;

    // version
    long int version_int = SNMP_VERSION_3;
    bufPtr = asn_build_int(bufPtr, &length, ASN_UNI_PRIM | ASN_INTEGER,
                           &version_int);
    if (!bufPtr) return SNMPv3_USM_ERROR;

    // globalData (already-encoded SEQUENCE)
    length -= globalDataLength;
    if (length < 0) return SNMPv3_USM_ERROR;
    memcpy(bufPtr, globalData, globalDataLength);
    bufPtr += globalDataLength;

    // msgSecurityParameters: empty OCTET STRING (RFC 5591 §4)
    unsigned char empty = 0;
    bufPtr = asn_build_string(bufPtr, &length,
                              ASN_UNI_PRIM | ASN_OCTET_STR,
                              &empty, 0);
    if (!bufPtr) return SNMPv3_USM_ERROR;

    // msgData: scopedPDU in plaintext, no wrapping OCTET STRING needed —
    // mp_v3 has already serialized the scopedPDU as an ASN.1 SEQUENCE,
    // which is the wire form per RFC 3412 §6.5 (msgData CHOICE with
    // plaintext-scopedPDU SEQUENCE selector).
    length -= scopedPDULength;
    if (length < 0) return SNMPv3_USM_ERROR;
    memcpy(bufPtr, scopedPDU, scopedPDULength);
    bufPtr += scopedPDULength;

    int contentLength = SAFE_INT_CAST(bufPtr - buf.get_ptr());

    // wrap in SEQUENCE
    int outRemaining = *wholeMsgLength;
    unsigned char *outPtr = asn_build_sequence(wholeMsg, &outRemaining,
                                               ASN_SEQ_CON, contentLength);
    if (!outPtr) return SNMPv3_USM_ERROR;
    if (outRemaining < contentLength) return SNMPv3_USM_ERROR;
    memcpy(outPtr, buf.get_ptr(), contentLength);
    outPtr += contentLength;
    *wholeMsgLength = SAFE_INT_CAST(outPtr - wholeMsg);

    LOG_BEGIN(loggerModuleName, INFO_LOG | 4);
    LOG("tsm: outgoing message built (length)");
    LOG(*wholeMsgLength);
    LOG_END;

    return SNMPv3_USM_OK;
}

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMPv3
