# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.20)
include(externals/xsflib/cmake/XsflibDeploymentTarget.cmake OPTIONAL)
# nitrosf2 --version reports this version. The file properties of the Windows program and the Info.plist of the macOS
# app show it too.
project(nitrosf2 VERSION 0.8.0 LANGUAGES CXX)

# The submodules: seqlib writes the MIDI, SoundFont and SFZ files. ntdlib contains the conversion of the DS's sound
# archives (ntdlib::sequence_export_ntr) and of Procyon Studio's driver (ntdlib::sequence_export_dse), the games'
# profiles as the conversion's options (ntdlib::sequence_export_ntr_profiles) and the converters' command-line frame
# (ntdlib::sequence_export). xsflib contains the common code that ntdlib builds on, and the CMake helpers. xsflib's
# XsflibProject.cmake sets the C++ standard, a release build by default, the static C runtime and the compiler options
# that keep the output the same on every platform. xsflib_project turns on NTDLIB_SEQUENCE_EXPORT, ntdlib's conversion
# of sequences, then adds the libraries. It also turns off clang-cl's -Wmissing-designated-field-initializers from
# clang 19 on, for every target and the libraries. A designated initializer names only the fields that differ from
# their defaults.
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/externals/xsflib/CMakeLists.txt")
  message(FATAL_ERROR "externals/xsflib is missing. Run: git submodule update --init")
endif()
include(externals/xsflib/cmake/XsflibProject.cmake)
xsflib_project(WARNINGS_ON_EVERY_TARGET ENABLE NTDLIB_SEQUENCE_EXPORT LIBRARIES seqlib xsflib ntdlib)

# The converter's set-up (src/converter.h), for the program and its test.
add_library(nitrosf2_core STATIC src/converter.cpp)
target_include_directories(nitrosf2_core PUBLIC src)
target_link_libraries(nitrosf2_core PUBLIC ntdlib::sequence_export_ntr_profiles)
target_compile_definitions(nitrosf2_core PUBLIC NITROSF2_VERSION="${PROJECT_VERSION}")

add_executable(nitrosf2 src/main.cpp)
target_link_libraries(nitrosf2 PRIVATE nitrosf2_core)
xsflib_add_version(nitrosf2 VERSION ${PROJECT_VERSION}
                   DESCRIPTION "Nintendo DS music converter" PRODUCT nitrosf2
                   COPYRIGHT "Copyright (c) 2026 the nitrosf2 authors. MIT licence.")

# Windows: UTF-8 as the code page. An image or a folder whose name the system's code page can't represent then opens.
xsflib_add_utf8_manifest(nitrosf2)

# Finder cannot drop files onto a command-line executable. Package it in a macOS droplet app, with the version in its
# Info.plist.
xsflib_add_droplet_tool(nitrosf2 APP_NAME Nitrosf2 VERSION ${PROJECT_VERSION}
                        DESCRIPTION "Drop DS or DSi cartridge images (.nds) or sound archives (.sdat) here to convert their music to MIDI, SoundFont and SFZ. Output goes in a folder beside each one."
                        PROMPT "Choose DS or DSi cartridge images (.nds) or sound archives (.sdat) to convert:")

# The tests. -DNITROSF2_TESTS=OFF leaves them out of a build that only makes the program, such as CI's macOS job.
option(NITROSF2_TESTS "Build nitrosf2's tests and register them with CTest." ON)
if(NITROSF2_TESTS)
  enable_testing()

  # The program reports the version it was built as, and it rejects --var 32=1. nitrosf2_units runs the unit test of
  # the converter's set-up (tests/nitrosf2_test.cpp without an argument). -DNITROSF2_TEST_ARCHIVE=path/to/archive.sdat
  # also converts every sequence of an archive or an image with that program.
  xsflib_add_converter_tests(nitrosf2 EXTENSION .sdat VERSION ${PROJECT_VERSION} LIBRARIES nitrosf2_core
                             UNITS nitrosf2_test
                             ARCHIVE_DESCRIPTION "Sound archive (.sdat) or cartridge image (.nds) for the conversion test")

  # A line of the program never lands in the middle of its status line.
  xsflib_add_print_check(src)

  # Load local_tests.cmake from each immediate subdirectory to register tests that use locally supplied files.
  xsflib_include_local_tests()
endif()
