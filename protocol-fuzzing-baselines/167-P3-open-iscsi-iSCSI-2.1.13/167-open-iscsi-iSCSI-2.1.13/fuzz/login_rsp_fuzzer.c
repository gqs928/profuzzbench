#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "initiator.h"
#include "iscsi_proto.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	iscsi_session_t *session;
	struct iscsi_hdr hdr;
	int sv[2];
	size_t written = 0;

	if (size < sizeof(struct iscsi_hdr) || size > 8192)
		return 0;
	if (socketpair(AF_UNIX, SOCK_STREAM, 0, sv))
		return 0;
	while (written < size) {
		ssize_t n = write(sv[1], data + written, size - written);
		if (n <= 0)
			break;
		written += (size_t)n;
	}
	if (written != size) {
		close(sv[0]);
		close(sv[1]);
		return 0;
	}
	close(sv[1]);

	session = calloc(1, sizeof(*session));
	if (!session) {
		close(sv[0]);
		close(sv[1]);
		return 0;
	}
	session->conn[0].session = session;
	session->conn[0].socket_fd = sv[0];
	(void)iscsi_io_recv_pdu(&session->conn[0], &hdr, ISCSI_DIGEST_NONE,
				session->conn[0].data,
				sizeof(session->conn[0].data),
				ISCSI_DIGEST_NONE, 1);
	close(sv[0]);
	free(session);
	return 0;
}
