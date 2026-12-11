#include <freerdp/client.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include "../fastpath.h"
#include "../surface.h"
#include "../window.h"
#include "../info.h"
#include "../multitransport.h"

static int direct_tcp_target = -1;
static int direct_tcp_peer = -1;
static unsigned long direct_tcp_connections;
static unsigned long direct_tcp_packets;
static unsigned long direct_tcp_errors;

static int transfer_all(int fd, uint8_t* data, size_t length, int sending)
{
	size_t done = 0;
	while (done < length)
	{
		ssize_t n = sending ? send(fd, data + done, length - done, 0)
		                    : recv(fd, data + done, length - done, 0);
		if (n > 0)
		{
			done += (size_t)n;
			continue;
		}
		if ((n < 0) && (errno == EINTR))
			continue;
		return -1;
	}
	return 0;
}

static int direct_tcp_init(void)
{
	int listener = -1;
	struct sockaddr_in address = { 0 };
	socklen_t addressLength = sizeof(address);
	listener = socket(AF_INET, SOCK_STREAM, 0);
	if (listener < 0)
		return -1;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	if ((bind(listener, (struct sockaddr*)&address, sizeof(address)) < 0) ||
	    (listen(listener, 1) < 0) ||
	    (getsockname(listener, (struct sockaddr*)&address, &addressLength) < 0))
		goto fail;
	direct_tcp_target = socket(AF_INET, SOCK_STREAM, 0);
	if ((direct_tcp_target < 0) ||
	    (connect(direct_tcp_target, (struct sockaddr*)&address, sizeof(address)) < 0))
		goto fail;
	direct_tcp_peer = accept(listener, NULL, NULL);
	if (direct_tcp_peer < 0)
		goto fail;
	close(listener);
	direct_tcp_connections++;
	return 0;
fail:
	if (listener >= 0)
		close(listener);
	if (direct_tcp_target >= 0)
		close(direct_tcp_target);
	direct_tcp_target = -1;
	return -1;
}

static uint8_t* direct_tcp_roundtrip(const uint8_t* data, size_t size)
{
	uint32_t frameLength = htonl((uint32_t)size);
	uint32_t receivedLength = 0;
	uint8_t* copy = (uint8_t*)malloc(size ? size : 1);
	if (!copy)
		return NULL;
	if (((direct_tcp_target < 0) && (direct_tcp_init() < 0)) ||
	    (transfer_all(direct_tcp_peer, (uint8_t*)&frameLength, sizeof(frameLength), 1) < 0) ||
	    (transfer_all(direct_tcp_peer, (uint8_t*)data, size, 1) < 0) ||
	    (transfer_all(direct_tcp_target, (uint8_t*)&receivedLength, sizeof(receivedLength), 0) < 0))
		goto fail;
	if ((ntohl(receivedLength) != size) ||
	    (transfer_all(direct_tcp_target, copy, size, 0) < 0))
		goto fail;
	direct_tcp_packets++;
	return copy;
fail:
	direct_tcp_errors++;
	free(copy);
	return NULL;
}

static void direct_tcp_report(void)
{
	if (getenv("FREERDP_DIRECT_TCP"))
		fprintf(stderr, "direct_freerdp_tcp connections=%lu packets=%lu transport_errors=%lu\n",
		        direct_tcp_connections, direct_tcp_packets, direct_tcp_errors);
	if (direct_tcp_target >= 0)
		close(direct_tcp_target);
	if (direct_tcp_peer >= 0)
		close(direct_tcp_peer);
}

static BOOL test_client(const uint8_t* Data, size_t Size)
{
	RDP_CLIENT_ENTRY_POINTS entry = WINPR_C_ARRAY_INIT;

	entry.Version = RDP_CLIENT_INTERFACE_VERSION;
	entry.Size = sizeof(RDP_CLIENT_ENTRY_POINTS_V1);
	entry.ContextSize = sizeof(rdpContext);

	rdpContext* context = freerdp_client_context_new(&entry);
	if (!context)
		goto fail;

	rdpRdp* rdp = context->rdp;
	WINPR_ASSERT(rdp);

	wStream sbuffer = WINPR_C_ARRAY_INIT;
	wStream* s = Stream_StaticConstInit(&sbuffer, Data, Size);

	{
		rdpFastPath* fastpath = rdp->fastpath;
		WINPR_ASSERT(fastpath);

		fastpath_recv_updates(fastpath, s);
		fastpath_recv_inputs(fastpath, s);

		UINT16 length = 0;
		fastpath_read_header_rdp(fastpath, s, &length);
		fastpath_decrypt(fastpath, s, &length);
	}

	{
		UINT16 length = 0;
		UINT16 flags = 0;
		UINT16 channelId = 0;
		UINT16 tpktLength = 0;
		UINT16 remainingLength = 0;
		UINT16 type = 0;
		UINT16 securityFlags = 0;
		UINT32 share_id = 0;
		BYTE compressed_type = 0;
		BYTE btype = 0;
		UINT16 compressed_len = 0;

		rdp_recv_callback(rdp->transport, s, rdp);
		rdp_read_security_header(rdp, s, &flags, &length);
		rdp_read_header(rdp, s, &length, &channelId);
		rdp_read_share_control_header(rdp, s, &tpktLength, &remainingLength, &type, &channelId);
		rdp_read_share_data_header(rdp, s, &length, &btype, &share_id, &compressed_type,
		                           &compressed_len);
		rdp_recv_enhanced_security_redirection_packet(rdp, s);
		rdp_recv_out_of_sequence_pdu(rdp, s, type, length);
		rdp_recv_message_channel_pdu(rdp, s, securityFlags);
	}
	{
		rdpUpdate* update = rdp->update;
		UINT16 channelId = 0;
		UINT16 length = 0;
		UINT16 pduSource = 0;
		UINT16 pduLength = 0;

		/* update/order PDUs are rejected unless the session is active */
		rdp->state = CONNECTION_STATE_ACTIVE;

		/* orders carry state between each other, so parse a whole sequence */
		if (!Stream_SetPosition(s, 0))
			goto fail;
		while (Stream_GetRemainingLength(s) > 0)
		{
			if (!update_recv_order(update, s))
				break;
		}

		update_recv_altsec_window_order(update, s);
		update_recv_play_sound(update, s);
		update_recv_pointer(update, s);
		update_recv_surfcmds(update, s);
		rdp_recv_get_active_header(rdp, s, &channelId, &length);
		rdp_recv_demand_active(rdp, s, pduSource, length);
		rdp_recv_confirm_active(rdp, s, pduLength);
	}
	{
		rdpNla* nla = nla_new(rdp->context, rdp->transport);
		nla_recv_pdu(nla, s);
		nla_free(nla);
	}
	{
		rdp_recv_heartbeat_packet(rdp, s);
		rdp->state = CONNECTION_STATE_SECURE_SETTINGS_EXCHANGE;
		rdp_recv_client_info(rdp, s);
		rdp_recv_save_session_info(rdp, s);
	}
	{
		freerdp_is_valid_mcs_create_request(Data, Size);
		freerdp_is_valid_mcs_create_response(Data, Size);
	}
	{
		multitransport_recv_request(rdp->multitransport, s);
		multitransport_recv_response(rdp->multitransport, s);
	}
	{
		autodetect_recv_request_packet(rdp->autodetect, RDP_TRANSPORT_TCP, s);
		autodetect_recv_response_packet(rdp->autodetect, RDP_TRANSPORT_TCP, s);
	}
	{
		rdp->state = CONNECTION_STATE_ACTIVE;
		rdp_recv_deactivate_all(rdp, s);
		rdp_recv_server_synchronize_pdu(rdp, s);
		rdp_recv_client_synchronize_pdu(rdp, s);

		rdp->state = CONNECTION_STATE_ACTIVE;
		rdp_recv_data_pdu(rdp, s);
		rdp_recv_font_map_pdu(rdp, s);
	}
fail:
	freerdp_client_context_free(context);
	return TRUE;
}

int LLVMFuzzerTestOneInput(const uint8_t* Data, size_t Size)
{
	if (getenv("FREERDP_DIRECT_TCP"))
	{
		uint8_t* received = direct_tcp_roundtrip(Data, Size);
		if (received)
		{
			test_client(received, Size);
			free(received);
		}
	}
	else
		test_client(Data, Size);
	return 0;
}

__attribute__((destructor)) static void direct_tcp_finalize(void)
{
	direct_tcp_report();
}
