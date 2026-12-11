#define _DEFAULT_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include <pjlib.h>
#include <pjlib-util.h>
#include <pjsip.h>
#include <pjsip/sip_transport_udp.h>
#include <pjsip/sip_util.h>

#define MAX_PACKET 5120

static pj_caching_pool caching_pool;
static pjsip_endpoint *endpt;
static pjsip_transport *udp_transport;
static pjsip_module app_module;
static int client_fd = -1;
static struct sockaddr_in server_addr;
static unsigned long packets_sent, requests_parsed, responses_sent, replies_received;
static int initialized;

static pj_bool_t on_rx_request(pjsip_rx_data *rdata)
{
    pjsip_tx_data *tdata = NULL;
    ++requests_parsed;
    if (pjsip_endpt_create_response(endpt, rdata, 200, NULL, &tdata) == PJ_SUCCESS &&
        tdata) {
        if (pjsip_endpt_send_response2(endpt, rdata, tdata, NULL, NULL) == PJ_SUCCESS)
            ++responses_sent;
    }
    return PJ_TRUE;
}

static void report_counts(void)
{
    fprintf(stderr,
            "DIRECT_SIP_METRICS packets_sent=%lu parsed_requests=%lu responses_sent=%lu replies_received=%lu\n",
            packets_sent, requests_parsed, responses_sent, replies_received);
}

static int initialize_target(void)
{
    pj_status_t status;
    pjsip_udp_transport_cfg cfg;
    pj_str_t loopback = pj_str("127.0.0.1");

    pj_log_set_level(0);
    if (pj_init() != PJ_SUCCESS || pjlib_util_init() != PJ_SUCCESS)
        return -1;
    pj_caching_pool_init(&caching_pool, &pj_pool_factory_default_policy, 2 * 1024 * 1024);
    status = pjsip_endpt_create(&caching_pool.factory, "pjsip-direct-sip", &endpt);
    if (status != PJ_SUCCESS || !endpt)
        return -1;

    pjsip_udp_transport_cfg_default(&cfg, pj_AF_INET());
    pj_sockaddr_in_init(&cfg.bind_addr.ipv4, &loopback, 0);
    status = pjsip_udp_transport_start2(endpt, &cfg, &udp_transport);
    if (status != PJ_SUCCESS || !udp_transport)
        return -1;

    memset(&app_module, 0, sizeof(app_module));
    app_module.name = pj_str("direct-sip-app");
    app_module.id = -1;
    app_module.priority = PJSIP_MOD_PRIORITY_APPLICATION;
    app_module.on_rx_request = &on_rx_request;
    status = pjsip_endpt_register_module(endpt, &app_module);
    if (status != PJ_SUCCESS)
        return -1;

    client_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_fd < 0)
        return -1;
    fcntl(client_fd, F_SETFL, fcntl(client_fd, F_GETFL, 0) | O_NONBLOCK);
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    server_addr.sin_port = htons(udp_transport->local_name.port);
    initialized = 1;
    atexit(report_counts);
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    pj_time_val timeout;
    char reply[2048];
    unsigned before;
    int i;

    if (size < 10 || size > MAX_PACKET)
        return 0;
    if (!initialized && initialize_target() != 0)
        return 0;
    timeout.sec = 0;
    timeout.msec = 1;

    before = requests_parsed;
    if (sendto(client_fd, data, size, 0, (struct sockaddr *)&server_addr,
               sizeof(server_addr)) == (ssize_t)size)
        ++packets_sent;

    /* Drive PJSIP's actual UDP transport event loop until this datagram is
     * parsed or the bounded per-input deadline expires. */
    for (i = 0; i < 20 && requests_parsed == before; ++i)
        pjsip_endpt_handle_events(endpt, &timeout);

    while (recv(client_fd, reply, sizeof(reply), 0) > 0)
        ++replies_received;
    return 0;
}
