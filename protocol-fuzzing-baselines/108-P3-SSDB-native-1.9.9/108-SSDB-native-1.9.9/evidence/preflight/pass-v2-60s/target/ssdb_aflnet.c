/* AFLNet request/response parser for the SSDB length-prefixed line protocol.
 * Packet := Block+ blank-line; Block := decimal-size line, exact data bytes,
 * then LF or CRLF. Data may itself contain line-ending bytes. */
#include <limits.h>
#include <string.h>

#include "alloc-inl.h"
#include "aflnet.h"

#define SSDB_MAX_BLOCK (64U * 1024U * 1024U)

static int line_end(const unsigned char *buf, unsigned int from,
                    unsigned int size, unsigned int *end_ref,
                    unsigned int *after_ref)
{
  unsigned int i;
  for (i = from; i < size; i++) {
    if (buf[i] == '\n') {
      *end_ref = i && buf[i - 1] == '\r' ? i - 1 : i;
      *after_ref = i + 1;
      return 0;
    }
  }
  return -1;
}

static int parse_block(const unsigned char *buf, unsigned int size,
                       unsigned int *cursor_ref, unsigned int *data_start_ref,
                       unsigned int *data_len_ref, int *packet_end_ref)
{
  unsigned int line, after, n = 0, i, body_end, next;
  if (line_end(buf, *cursor_ref, size, &line, &after) != 0 || line == *cursor_ref)
    return -1;
  for (i = *cursor_ref; i < line; i++) {
    unsigned int digit;
    if (buf[i] < '0' || buf[i] > '9') return -1;
    digit = buf[i] - '0';
    if (n > (UINT_MAX - digit) / 10) return -1;
    n = n * 10 + digit;
  }
  if (n > SSDB_MAX_BLOCK || n > size - after) return -1;
  body_end = after + n;
  if (body_end < size && buf[body_end] == '\n') next = body_end + 1;
  else if (body_end + 1 < size && buf[body_end] == '\r' && buf[body_end + 1] == '\n') next = body_end + 2;
  else return -1;

  *data_start_ref = after;
  *data_len_ref = n;
  *packet_end_ref = 0;
  if (next < size && buf[next] == '\n') {
    next++;
    *packet_end_ref = 1;
  } else if (next + 1 < size && buf[next] == '\r' && buf[next + 1] == '\n') {
    next += 2;
    *packet_end_ref = 1;
  }
  *cursor_ref = next;
  return 0;
}

region_t *extract_requests_ssdb(unsigned char *buf, unsigned int buf_size,
                                unsigned int *region_count_ref)
{
  region_t *regions = NULL;
  unsigned int count = 0, packet_start = 0, cursor = 0;
  while (cursor < buf_size) {
    unsigned int data_start, data_len;
    int packet_end;
    unsigned int previous = cursor;
    if (buf[cursor] == '\n') { cursor++; packet_start = cursor; continue; }
    if (buf[cursor] == '\r' && cursor + 1 < buf_size && buf[cursor + 1] == '\n') {
      cursor += 2; packet_start = cursor; continue;
    }
    if (parse_block(buf, buf_size, &cursor, &data_start, &data_len, &packet_end) != 0 || cursor <= previous) {
      cursor = buf_size;
      packet_end = 1;
    }
    (void)data_start;
    (void)data_len;
    if (packet_end || cursor == buf_size) {
      unsigned int packet_end_byte = cursor ? cursor - 1 : 0;
      regions = (region_t *)ck_realloc(regions, (count + 1) * sizeof(region_t));
      regions[count].start_byte = (int)packet_start;
      regions[count].end_byte = (int)packet_end_byte;
      regions[count].modifiable = 1;
      regions[count].state_sequence = NULL;
      regions[count].state_count = 0;
      count++;
      packet_start = cursor;
    }
  }
  *region_count_ref = count;
  return regions;
}

static unsigned int response_state(const unsigned char *buf,
                                   unsigned int start, unsigned int size)
{
  if (size == 2 && !memcmp(buf + start, "ok", 2)) return 1;
  if (size == 9 && !memcmp(buf + start, "not_found", 9)) return 2;
  if (size == 5 && !memcmp(buf + start, "error", 5)) return 3;
  if (size == 6 && !memcmp(buf + start, "client", 6)) return 4;
  if (size == 5 && !memcmp(buf + start, "hello", 5)) return 5;
  return 99;
}

unsigned int *extract_response_codes_ssdb(unsigned char *buf,
                                          unsigned int buf_size,
                                          unsigned int *state_count_ref)
{
  unsigned int *states = (unsigned int *)ck_alloc(sizeof(unsigned int));
  unsigned int count = 1, cursor = 0, block_index = 0;
  states[0] = 0;
  while (cursor < buf_size) {
    unsigned int data_start, data_len;
    int packet_end;
    if (buf[cursor] == '\n') { cursor++; block_index = 0; continue; }
    if (buf[cursor] == '\r' && cursor + 1 < buf_size && buf[cursor + 1] == '\n') {
      cursor += 2; block_index = 0; continue;
    }
    if (parse_block(buf, buf_size, &cursor, &data_start, &data_len, &packet_end) != 0)
      break;
    states = (unsigned int *)ck_realloc(states, (count + 1) * sizeof(unsigned int));
    states[count++] = block_index == 0 ? response_state(buf, data_start, data_len)
                                        : 20 + (block_index % 40);
    block_index++;
    if (packet_end) block_index = 0;
  }
  *state_count_ref = count;
  return states;
}
