# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/source/deps/quicly")
  file(MAKE_DIRECTORY "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/source/deps/quicly")
endif()
file(MAKE_DIRECTORY
  "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly"
  "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly-cli-prefix"
  "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly-cli-prefix/tmp"
  "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly-cli-prefix/src/quicly-cli-stamp"
  "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly-cli-prefix/src"
  "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly-cli-prefix/src/quicly-cli-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly-cli-prefix/src/quicly-cli-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/kali/Documents/ChatGPT/模糊测试/deliverables/12-protocol-baselines-2026-11-03-framework/135-H2O-HTTP-2026-11-14/results/build/cmake/quicly-cli-prefix/src/quicly-cli-stamp${cfgdir}") # cfgdir has leading slash
endif()
