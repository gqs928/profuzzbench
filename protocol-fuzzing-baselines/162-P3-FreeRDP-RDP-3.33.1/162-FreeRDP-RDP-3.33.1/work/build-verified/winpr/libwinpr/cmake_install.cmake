# Install script for directory: /home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/git-source-verified/winpr/libwinpr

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
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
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
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
  foreach(file
      "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libwinpr3.so.3.33.1"
      "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libwinpr3.so.3"
      )
    if(EXISTS "${file}" AND
       NOT IS_SYMLINK "${file}")
      file(RPATH_CHECK
           FILE "${file}"
           RPATH "$ORIGIN/../lib")
    endif()
  endforeach()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/libwinpr3.so.3.33.1"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/libwinpr3.so.3"
    )
  foreach(file
      "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libwinpr3.so.3.33.1"
      "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/libwinpr3.so.3"
      )
    if(EXISTS "${file}" AND
       NOT IS_SYMLINK "${file}")
      file(RPATH_CHANGE
           FILE "${file}"
           OLD_RPATH "::::::::::::::"
           NEW_RPATH "$ORIGIN/../lib")
      if(CMAKE_INSTALL_DO_STRIP)
        execute_process(COMMAND "/usr/bin/strip" "${file}")
      endif()
    endif()
  endforeach()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "libraries" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/libwinpr3.so")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/synch/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/library/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/file/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/comm/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/credentials/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/pipe/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/interlocked/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/security/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/environment/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/crypto/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/path/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/io/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/memory/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/ncrypt/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/input/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/shell/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/utils/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/error/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/timezone/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/sysinfo/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/pool/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/handle/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/thread/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/registry/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/winsock/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/sspi/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/sspicli/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/crt/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/bcrypt/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/rpc/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/wtsapi/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/dsparse/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/smartcard/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/ndr/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/nt/cmake_install.cmake")
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/clipboard/cmake_install.cmake")

endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/162-FreeRDP-RDP-3.33.1/work/build-verified/winpr/libwinpr/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
