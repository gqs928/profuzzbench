# Install script for directory: /home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200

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
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/libprotobuf-mutator/libprotobuf-mutatorTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/libprotobuf-mutator/libprotobuf-mutatorTargets.cmake"
         "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/CMakeFiles/Export/dd1b96645be4dc697a4acb8315e81a71/libprotobuf-mutatorTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/libprotobuf-mutator/libprotobuf-mutatorTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/libprotobuf-mutator/libprotobuf-mutatorTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/libprotobuf-mutator" TYPE FILE FILES "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/CMakeFiles/Export/dd1b96645be4dc697a4acb8315e81a71/libprotobuf-mutatorTargets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/libprotobuf-mutator" TYPE FILE FILES "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/CMakeFiles/Export/dd1b96645be4dc697a4acb8315e81a71/libprotobuf-mutatorTargets-relwithdebinfo.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/libprotobuf-mutator" TYPE FILE FILES "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/libprotobuf-mutatorConfig.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/pkgconfig" TYPE FILE FILES "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/libprotobuf-mutator.pc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/libprotobuf-mutator" TYPE DIRECTORY FILES
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/./port"
    "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/./src"
    FILES_MATCHING REGEX "/[^/]*\\.h$")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/src/cmake_install.cmake")

endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
if(CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_COMPONENT MATCHES "^[a-zA-Z0-9_.+-]+$")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
  else()
    string(MD5 CMAKE_INST_COMP_HASH "${CMAKE_INSTALL_COMPONENT}")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INST_COMP_HASH}.txt")
    unset(CMAKE_INST_COMP_HASH)
  endif()
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/137-nginx-HTTP-1.30.8/source/libprotobuf-mutator-a0448e5055e4740774e00d496f016d9fcd572200/build-host/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
