#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include "../source/samba-4.25.1/lib/compression/lzxpress.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  static uint8_t output[1024 * 1024];
  if (size <= UINT32_MAX) {
    lzxpress_decompress(data, (uint32_t)size, output, sizeof(output));
  }
  return 0;
}
