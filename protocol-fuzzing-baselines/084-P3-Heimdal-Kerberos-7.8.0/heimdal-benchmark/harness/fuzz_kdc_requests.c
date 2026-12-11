#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <netinet/in.h>

#include "kdc_locl.h"

sig_atomic_t exit_flag = 0;
int detach_from_console = 0;
int daemon_child = 0;
int do_bonjour = 0;

static krb5_context kdc_context;
static krb5_kdc_configuration *kdc_config;
static unsigned long request_count;
static unsigned long claimed_count;
static unsigned long response_count;

static void print_summary(void)
{
    fprintf(stderr, "heimdal_kdc_requests=%lu\n", request_count);
    fprintf(stderr, "heimdal_kdc_claimed=%lu\n", claimed_count);
    fprintf(stderr, "heimdal_kdc_responses=%lu\n", response_count);
}

int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    static char program[] = "heimdal-kdc-fuzzer";
    static char config_option[] = "-c";
    static char config_path[] = "/opt/benchmark/kdc.conf";
    char *config_argv[] = {program, config_option, config_path, NULL};
    int optidx = 0;

    if (krb5_init_context(&kdc_context) != 0)
        return 1;
    kdc_config = configure(kdc_context, 3, config_argv, &optidx);
    krb5_kdc_update_time(NULL);
    atexit(print_summary);
    return kdc_config == NULL;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct sockaddr_in peer;
    krb5_data reply;
    krb5_boolean prepend_length = TRUE;
    krb5_error_code ret;

    memset(&peer, 0, sizeof(peer));
    peer.sin_family = AF_INET;
    peer.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    peer.sin_port = htons(49152);
    memset(&reply, 0, sizeof(reply));

    request_count++;
    ret = krb5_kdc_process_request(kdc_context, kdc_config,
                                   (unsigned char *)data, size,
                                   &reply, &prepend_length,
                                   "127.0.0.1", (struct sockaddr *)&peer, 1);
    if (ret != -1)
        claimed_count++;
    if (reply.data != NULL && reply.length != 0)
        response_count++;
    krb5_data_free(&reply);
    return 0;
}
