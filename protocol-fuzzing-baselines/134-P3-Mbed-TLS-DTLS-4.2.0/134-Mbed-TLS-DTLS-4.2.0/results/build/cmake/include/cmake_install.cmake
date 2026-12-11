# Install script for directory: /home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "RelWithDebInfo")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/llvm-objdump-21")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/mbedtls" TYPE FILE PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ FILES
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/build_info.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/debug.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/error.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/mbedtls_config.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/net_sockets.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/oid.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/pkcs7.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/ssl.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/ssl_cache.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/ssl_ciphersuites.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/ssl_cookie.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/ssl_ticket.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/timing.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/version.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/x509.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/x509_crl.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/x509_crt.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/x509_csr.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/mbedtls/private" TYPE FILE PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ FILES
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/private/config_adjust_ssl.h"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/source/mbedtls-4.2.0/include/mbedtls/private/config_adjust_x509.h"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/134-Mbed-TLS-DTLS-4.2.0/results/build/cmake/include/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
