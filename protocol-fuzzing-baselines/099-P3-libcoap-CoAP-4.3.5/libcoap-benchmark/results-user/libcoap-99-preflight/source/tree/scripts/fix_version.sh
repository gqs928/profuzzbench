#/bin/sh

FILES="coap_config.h.contiki \
  coap_config.h.riot \
  coap_config.h.windows \
  examples/lwip/config/coap_config.h \
  include/coap3/coap.h"

for file in $FILES ; do
  sed -i $file -e 's/#define PACKAGE_NAME ".*"/#define PACKAGE_NAME "libcoap"/g'
  sed -i $file -e 's/#define PACKAGE_STRING ".*"/#define PACKAGE_STRING "libcoap 4.3.5"/g'
  sed -i $file -e 's/#define PACKAGE_VERSION ".*"/#define PACKAGE_VERSION "4.3.5"/g'
  sed -i $file -e 's/#define PACKAGE_TARNAME ".*"/#define PACKAGE_TARNAME "libcoap"/g'

  sed -i $file -e 's/#define LIBCOAP_PACKAGE_BUGREPORT (.*)/#define LIBCOAP_PACKAGE_BUGREPORT (libcoap-developers@lists.sourceforge.net)/g'
  sed -i $file -e 's/#define LIBCOAP_PACKAGE_STRING ".*"/#define LIBCOAP_PACKAGE_STRING "libcoap 4.3.5"/g'
  sed -i $file -e 's^#define LIBCOAP_PACKAGE_URL ".*"^#define LIBCOAP_PACKAGE_URL "https://libcoap.net/"^g'
  sed -i $file -e 's/#define LIBCOAP_PACKAGE_VERSION ".*"/#define LIBCOAP_PACKAGE_VERSION "4.3.5"/g'
  sed -i $file -e 's/#define LIBCOAP_VERSION (.*)/#define LIBCOAP_VERSION (4003005ULL)/g'
done

for file in CMakeLists.txt ; do
  sed -i $file -e 's/^  VERSION .*$/  VERSION 4.3.5/g'
  sed -i $file -e 's/set(LIBCOAP_API_VERSION .*)$/set(LIBCOAP_API_VERSION 3)/g'
  sed -i $file -e 's/set(LIBCOAP_ABI_VERSION .*)$/set(LIBCOAP_ABI_VERSION 3.2.0)/g'
done
