/**
 * @file
 * @brief command line fuzz (data scrambling) interface for security testing
 * @author Anthony Delorenzo <anthony@crystalpeaksecurity.com>
 * @date 2023
 * @copyright SPDX-License-Identifier: MIT
 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#ifdef REPLAY_STANDALONE
#include <dirent.h>
#include <sys/stat.h>
#endif
/* BACnet Stack defines - first */
#include "bacnet/bacdef.h"
/* BACnet Stack API */
#include "bacnet/bactext.h"
#include "bacnet/bacerror.h"
#include "bacnet/iam.h"
#include "bacnet/list_element.h"
#include "bacnet/arf.h"
#include "bacnet/npdu.h"
#include "bacnet/apdu.h"
#include "bacnet/version.h"
/* some demo modules we use */
#include "bacnet/basic/sys/debug.h"
#include "bacnet/basic/tsm/tsm.h"
#include "bacnet/basic/binding/address.h"
#include "bacnet/basic/object/device.h"
#include "bacnet/basic/services.h"
/* port agnostic file */
#include "bacport.h"
/* our datalink layers */
#include "bacnet/datalink/dlmstp.h"
#include "bacnet/datalink/bip.h"
#include "bacnet/datalink/bvlc.h"
#include "bacnet/basic/bbmd/h_bbmd.h"

// Pull in all of this...
#include "../router-mstp/main.c"

static void Init_Service_Handlers(void)
{
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_WHO_IS, handler_who_is_unicast);
    apdu_set_unconfirmed_handler(SERVICE_UNCONFIRMED_WHO_HAS, handler_who_has);
    apdu_set_unrecognized_service_handler_handler(handler_unrecognized_service);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_READ_PROPERTY, handler_read_property);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_READ_PROP_MULTIPLE, handler_read_property_multiple);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_WRITE_PROPERTY, handler_write_property);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_READ_RANGE, handler_read_range);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_REINITIALIZE_DEVICE, handler_reinitialize_device);
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_UTC_TIME_SYNCHRONIZATION, handler_timesync_utc);
    apdu_set_unconfirmed_handler(
        SERVICE_UNCONFIRMED_TIME_SYNCHRONIZATION, handler_timesync);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_SUBSCRIBE_COV, handler_cov_subscribe);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_DEVICE_COMMUNICATION_CONTROL,
        handler_device_communication_control);
    apdu_set_unconfirmed_handler(SERVICE_UNCONFIRMED_WHO_IS, handler_who_is);
    apdu_set_unrecognized_service_handler_handler(handler_unrecognized_service);
    apdu_set_confirmed_handler(
        SERVICE_CONFIRMED_READ_PROPERTY, handler_read_property);
    apdu_set_unconfirmed_handler(SERVICE_UNCONFIRMED_I_AM, handler_i_am_add);
}

/*
 * FIXME: This is a hack to get things linking correctly
 */
extern int cov_subscribe(void)
{
    return 0;
}
extern bool Device_Value_List_Supported(BACNET_OBJECT_TYPE object_type)
{
    (void)object_type;
    return false;
}
bool Device_Is_Configuration_File(uint32_t instance)
{
    (void)instance;
    return false;
}

void Device_Backup_Failure_Timeout_Restart(void)
{
}

bool Device_Create_Object(BACNET_CREATE_OBJECT_DATA *data)
{
    (void)data;
    return false;
}

bool Device_Delete_Object(BACNET_DELETE_OBJECT_DATA *data)
{
    (void)data;
    return false;
}

extern bool Device_COV(BACNET_OBJECT_TYPE object_type, uint32_t object_instance)
{
    return false;
}
extern void
Device_COV_Clear(BACNET_OBJECT_TYPE object_type, uint32_t object_instance)
{
    return;
}

extern bool Device_Encode_Value_List(
    BACNET_OBJECT_TYPE object_type,
    uint32_t object_instance,
    BACNET_PROPERTY_VALUE *value_list)
{
    return false;
}

extern int Device_Add_List_Element(BACNET_LIST_ELEMENT_DATA *list_element)
{
    return BACNET_STATUS_ERROR;
}

extern int Device_Remove_List_Element(BACNET_LIST_ELEMENT_DATA *list_element)
{
    return BACNET_STATUS_ERROR;
}

extern bool Device_Write_Property_Local(BACNET_WRITE_PROPERTY_DATA *wp_data)
{
    return false;
}

/* Direct BACnet/IP driver: fuzz bytes are framed as an Original-Unicast-NPDU,\n * sent through a real loopback UDP socket, received and BVLC-decoded by the\n * production Linux BIP datalink, then passed to the upstream router handler. */
extern int bip_get_socket(void);
static int Fuzz_Client_Socket = -1;
static struct sockaddr_in Fuzz_Server_Address;
static uint64_t Inputs_Seen;
static uint64_t UDP_Datagrams_Sent;
static uint64_t UDP_Datagrams_Received;
static uint64_t BVLC_Decoded;
static uint64_t Target_Handler_Calls;
static uint64_t UDP_Responses;
static uint64_t Socket_Errors;

static void direct_drive_stats(void)
{
    fprintf(stderr,
        "BACNETIP_DIRECT_FINAL inputs=%llu udp_sent=%llu udp_received=%llu "
        "bvlc_decoded=%llu target_handler_calls=%llu responses=%llu socket_errors=%llu\n",
        (unsigned long long)Inputs_Seen,
        (unsigned long long)UDP_Datagrams_Sent,
        (unsigned long long)UDP_Datagrams_Received,
        (unsigned long long)BVLC_Decoded,
        (unsigned long long)Target_Handler_Calls,
        (unsigned long long)UDP_Responses,
        (unsigned long long)Socket_Errors);
    fflush(stderr);
}

int LLVMFuzzerInitialize(int *argc, char ***argv)
{
    int flags;
    struct sockaddr_in bound = { 0 };
    socklen_t bound_len = sizeof(bound);
    (void)argc;
    (void)argv;

    bip_set_port(0);
    bip_set_broadcast_port(0);
    bip_set_broadcast_binding("127.0.0.1");
    if (!bip_init("lo")) {
        fprintf(stderr, "BACNETIP_DIRECT_INIT_FAIL bip_init(loopback)\n");
        return 1;
    }
    if (getsockname(bip_get_socket(), (struct sockaddr *)&bound, &bound_len) < 0) {
        perror("getsockname(BIP)");
        bip_cleanup();
        return 1;
    }
    Fuzz_Client_Socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (Fuzz_Client_Socket < 0) {
        perror("socket(client)");
        bip_cleanup();
        return 1;
    }
    flags = fcntl(Fuzz_Client_Socket, F_GETFL, 0);
    if (flags < 0 || fcntl(Fuzz_Client_Socket, F_SETFL, flags | O_NONBLOCK) < 0) {
        perror("fcntl(client)");
        close(Fuzz_Client_Socket);
        Fuzz_Client_Socket = -1;
        bip_cleanup();
        return 1;
    }
    memset(&Fuzz_Server_Address, 0, sizeof(Fuzz_Server_Address));
    Fuzz_Server_Address.sin_family = AF_INET;
    Fuzz_Server_Address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    Fuzz_Server_Address.sin_port = bound.sin_port;
    atexit(direct_drive_stats);
    return 0;
}

int LLVMFuzzerTestOneInput(uint8_t *data, size_t size)
{
    uint8_t packet[BIP_MPDU_MAX] = { 0 };
    uint8_t npdu[BIP_MPDU_MAX] = { 0 };
    size_t payload_len = 0;
    size_t packet_len = 0;
    uint16_t npdu_len = 0;
    BACNET_ADDRESS src = { 0 };
    ssize_t sent;
    ssize_t got;

    Inputs_Seen++;
    if (Fuzz_Client_Socket < 0) {
        Socket_Errors++;
        return 0;
    }
    payload_len = size;
    if (payload_len > (size_t)BIP_MPDU_MAX - 6) {
        payload_len = (size_t)BIP_MPDU_MAX - 6;
    }
    if (payload_len == 0) {
        packet[4] = BACNET_PROTOCOL_VERSION;
        packet[5] = 0;
        payload_len = 2;
    } else {
        memcpy(&packet[4], data, payload_len);
    }
    packet_len = payload_len + 4;
    packet[0] = BVLL_TYPE_BACNET_IP;
    packet[1] = BVLC_ORIGINAL_UNICAST_NPDU;
    packet[2] = (uint8_t)(packet_len >> 8);
    packet[3] = (uint8_t)(packet_len & 0xff);

    sent = sendto(Fuzz_Client_Socket, packet, packet_len, 0,
        (struct sockaddr *)&Fuzz_Server_Address, sizeof(Fuzz_Server_Address));
    if (sent != (ssize_t)packet_len) {
        Socket_Errors++;
        return 0;
    }
    UDP_Datagrams_Sent++;
    npdu_len = bip_receive(&src, npdu, sizeof(npdu), 100);
    if (npdu_len > 0) {
        UDP_Datagrams_Received++;
        BVLC_Decoded++;
        Init_Service_Handlers();
        my_routing_npdu_handler(BIP_Net, &src, npdu, npdu_len);
        Target_Handler_Calls++;
    } else {
        Socket_Errors++;
    }
    while ((got = recv(Fuzz_Client_Socket, packet, sizeof(packet), MSG_DONTWAIT)) > 0) {
        UDP_Responses++;
    }
    if (got < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
        Socket_Errors++;
    }
    return 0;
}

#ifdef REPLAY_STANDALONE
int main(int argc, char **argv)
{
    DIR *directory;
    struct dirent *entry;
    char path[4096];
    uint8_t *data;
    FILE *input;
    long length;
    size_t count = 0;
    if (argc != 2) {
        fprintf(stderr, "usage: replay CORPUS_DIR\\n");
        return 2;
    }
    if (LLVMFuzzerInitialize(&argc, &argv) != 0) return 1;
    directory = opendir(argv[1]);
    if (!directory) { perror("opendir corpus"); return 1; }
    while ((entry = readdir(directory)) != NULL) {
        struct stat st;
        if (entry->d_name[0] == '.') continue;
        if (snprintf(path, sizeof(path), "%s/%s", argv[1], entry->d_name) >= (int)sizeof(path)) {
            closedir(directory); return 1;
        }
        if (stat(path, &st) != 0 || !S_ISREG(st.st_mode)) continue;
        input = fopen(path, "rb");
        if (!input) { perror("fopen corpus" ); closedir(directory); return 1; }
        if (fseek(input, 0, SEEK_END) != 0 || (length = ftell(input)) < 0 ||
            fseek(input, 0, SEEK_SET) != 0) {
            fclose(input); closedir(directory); return 1;
        }
        data = malloc(length ? (size_t)length : 1);
        if (!data) { fclose(input); closedir(directory); return 1; }
        if (fread(data, 1, (size_t)length, input) != (size_t)length) {
            free(data); fclose(input); closedir(directory); return 1;
        }
        fclose(input);
        LLVMFuzzerTestOneInput(data, (size_t)length);
        free(data);
        count++;
    }
    closedir(directory);
    printf("BACNETIP_DIRECT_REPLAY files=%zu\n", count);
    return 0;
}
#endif
