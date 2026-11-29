#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdbool.h>
#include <limits.h>

#include "natsp.h"
#include "parser.h"

static bool within_payload_limit(const uint8_t *data, size_t size)
{
    for (size_t i = 0; i < size;) {
        if (data[i] < '0' || data[i] > '9') {
            i++;
            continue;
        }
        size_t value = 0;
        while (i < size && data[i] >= '0' && data[i] <= '9') {
            unsigned digit = data[i++] - '0';
            if (value > (1U << 20) / 10U ||
                (value == (1U << 20) / 10U && digit > (1U << 20) % 10U))
                return false;
            value = value * 10U + digit;
        }
    }

    size_t pos = 0;
    while (pos < size) {
        size_t end = pos;
        size_t starts[16];
        size_t lengths[16];
        size_t count = 0;
        while (end < size && data[end] != '\n') end++;
        size_t i = pos;
        while (i < end && count < 16) {
            while (i < end && (data[i] == ' ' || data[i] == '\t' || data[i] == '\r')) i++;
            if (i == end) break;
            starts[count] = i;
            while (i < end && data[i] != ' ' && data[i] != '\t' && data[i] != '\r') i++;
            lengths[count] = i - starts[count];
            count++;
        }
        bool message = count > 0 &&
            ((lengths[0] == 3 && strncasecmp((const char *) data + starts[0], "MSG", 3) == 0) ||
             (lengths[0] == 4 && strncasecmp((const char *) data + starts[0], "HMSG", 4) == 0));
        if (message) {
            unsigned long long final_number = 0;
            bool final_numeric = false;
            for (size_t k = 1; k < count; k++) {
                bool numeric = lengths[k] > 0;
                size_t j = starts[k];
                if (data[j] == '-') j++;
                if (j == starts[k] + lengths[k]) numeric = false;
                for (; numeric && j < starts[k] + lengths[k]; j++)
                    if (data[j] < '0' || data[j] > '9') numeric = false;
                if (!numeric) continue;
                unsigned long long value = 0;
                for (j = starts[k]; j < starts[k] + lengths[k]; j++) {
                    if (data[j] == '-') return false;
                    unsigned digit = data[j] - '0';
                    if (value > (1U << 20) / 10U) return false;
                    value = value * 10U + digit;
                    if (value > (1U << 20)) return false;
                }
                if (k == count - 1) {
                    final_number = value;
                    final_numeric = true;
                }
            }
            if (count >= 4 && final_numeric &&
                (end == size || final_number > size - end - 1)) return false;
        }
        pos = end < size ? end + 1 : size;
    }
    return true;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    natsConnection conn;
    natsParser *parser = NULL;
    char *input = NULL;

    if (size > (1U << 20) || !within_payload_limit(data, size))
        return 0;

    memset(&conn, 0, sizeof(conn));
    if (natsMutex_Create(&conn.mu) != NATS_OK ||
        natsMutex_Create(&conn.subsMu) != NATS_OK ||
        natsOptions_Create(&conn.opts) != NATS_OK ||
        natsBuf_Create(&conn.pending, 256) != NATS_OK ||
        natsHash_Create(&conn.subs, 16) != NATS_OK ||
        natsParser_Create(&parser) != NATS_OK) {
        natsBuf_Destroy(conn.pending);
        natsHash_Destroy(conn.subs);
        natsMutex_Destroy(conn.mu);
        natsMutex_Destroy(conn.subsMu);
        natsOptions_Destroy(conn.opts);
        return 0;
    }
    conn.ps = parser;
    conn.respMux.sid = -1;
    conn.usePending = true;

    if (size > 0) {
        input = (char *) malloc(size);
        if (input != NULL) {
            memcpy(input, data, size);
            (void) natsParser_Parse(&conn, input, (int) size);
            free(input);
        }
    }

    natsParser_Destroy(parser);
    natsBuf_Destroy(conn.pending);
    natsHash_Destroy(conn.subs);
    free(conn.info.id);
    free(conn.info.name);
    free(conn.info.host);
    free(conn.info.version);
    free(conn.info.nonce);
    free(conn.info.clientIP);
    for (int i = 0; i < conn.info.connectURLsCount; i++)
        free(conn.info.connectURLs[i]);
    free(conn.info.connectURLs);
    natsOptions_Destroy(conn.opts);
    natsMutex_Destroy(conn.subsMu);
    natsMutex_Destroy(conn.mu);
    return 0;
}
