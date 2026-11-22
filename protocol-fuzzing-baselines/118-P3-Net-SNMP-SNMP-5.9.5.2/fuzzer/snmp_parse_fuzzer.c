#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>
#include <net-snmp/library/snmp_api.h>

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int snmp_bench_parse_one(const uint8_t *data, size_t size) {
    netsnmp_session session;
    netsnmp_pdu *pdu;
    uint8_t *packet;
    int result;

    if (size == 0 || size > 65535) {
        return -1;
    }

    snmp_sess_init(&session);
    pdu = (netsnmp_pdu *)calloc(1, sizeof(*pdu));
    packet = (uint8_t *)malloc(size);
    if (pdu == NULL || packet == NULL) {
        free(pdu);
        free(packet);
        abort();
    }

    memcpy(packet, data, size);
    result = snmp_parse(NULL, &session, pdu, (u_char *)packet, size);
    snmp_free_pdu(pdu);
    netsnmp_cleanup_session(&session);
    free(packet);
    return result;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    (void)snmp_bench_parse_one(data, size);
    return 0;
}
