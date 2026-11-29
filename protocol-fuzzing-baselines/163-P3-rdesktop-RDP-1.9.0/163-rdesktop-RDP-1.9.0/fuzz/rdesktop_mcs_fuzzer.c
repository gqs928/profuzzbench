#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../source/rdesktop/mcs.c"
#include "../source/rdesktop/asn.c"
#include "../source/rdesktop/stream.c"

char g_codepage[16] = "UTF-8";
VCHANNEL g_channels[1];
unsigned int g_num_channels;

static jmp_buf rejected_packet;
static STREAM input_stream;

void *xmalloc(int size)
{
    return malloc((size_t)size);
}

void *xrealloc(void *ptr, size_t size)
{
    return realloc(ptr, size ? size : 1);
}

void xfree(void *ptr)
{
    free(ptr);
}

void logger(log_subject_t subject, log_level_t level, char *format, ...)
{
    (void)subject;
    (void)level;
    (void)format;
}

void _rdp_protocol_error(const char *file, int line, const char *func,
                         const char *message, STREAM stream)
{
    (void)file;
    (void)line;
    (void)func;
    (void)message;
    (void)stream;
    longjmp(rejected_packet, 1);
}

STREAM iso_recv(RD_BOOL *is_fastpath, uint8 *fastpath_hdr)
{
    *is_fastpath = False;
    *fastpath_hdr = 0;
    return input_stream;
}

STREAM iso_init(int length)
{
    (void)length;
    return NULL;
}

void iso_send(STREAM stream)
{
    (void)stream;
}

RD_BOOL iso_connect(char *server, char *username, char *domain, char *password,
                    RD_BOOL reconnect, uint32 *selected_protocol)
{
    (void)server;
    (void)username;
    (void)domain;
    (void)password;
    (void)reconnect;
    (void)selected_protocol;
    return False;
}

void iso_disconnect(void)
{
}

void iso_reset_state(void)
{
}

void sec_process_mcs_data(STREAM stream)
{
    stream->p = stream->end;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    unsigned char *copy;

    if (size > 65536)
        return 0;

    copy = malloc(size ? size : 1);
    if (copy == NULL)
        abort();
    if (size)
        memcpy(copy, data, size);

    input_stream = s_inherit(copy, (unsigned int)size);
    input_stream->end = input_stream->data + size;
    if (setjmp(rejected_packet) == 0)
        (void)mcs_recv_connect_response(NULL);

    s_free(input_stream);
    input_stream = NULL;
    return 0;
}
