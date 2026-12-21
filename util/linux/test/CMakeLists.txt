# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2025 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this header file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END


# Stop if cmake version is below 3.10
cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

# Project name and enable C++ support
project(libmlutil-test VERSION 1.0.0 LANGUAGES C CXX)

# Require C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Check for Magic Lantern environment variables
if (DEFINED ENV{MLE_ROOT})
  message(STATUS "MLE_ROOT=" $ENV{MLE_ROOT})
else()
  message(STATUS "MLE_ROOT NOT SET")
  set(ENV{MLE_ROOT} "/opt/MagicLantern")
  message(STATUS "Using " $ENV{MLE_ROOT})
endif()

# Fail early if one of the required packages cannot be found. The tests are
# run against libmlutil, which must already be installed in $MLE_ROOT.
find_package(GTest REQUIRED)
find_package(Threads REQUIRED)
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  set(names mlutild mlutil)
else()
  set(names mlutil mlutild)
endif()
find_library(MLUTIL_LIBRARY
  NAMES ${names}
  HINTS $ENV{MLE_ROOT}/lib
  NO_DEFAULT_PATH)
if (NOT MLUTIL_LIBRARY)
  message(FATAL_ERROR
    "Could not find libmlutil in $ENV{MLE_ROOT}/lib. "
    "Install mle-core-util into MLE_ROOT first.")
endif()
message(STATUS "Using ${MLUTIL_LIBRARY}")

# Specify the compiler macro definitions
add_compile_definitions(
  MLE_NOT_UTIL_DLL
  MLE_DEBUG)

# Specify the include directories for the header files
include_directories(
  include
  ../include
  ../../common/include
  $ENV{MLE_ROOT}/include)

# The unit test library, libmlutiltest. Like the autotools build, it is not
# linked against Google Test or libmlutil; the symbols are resolved by
# exampleProgram, which loads it.
# A wrong printf format in an assert macro fails the build.
set_source_files_properties(libmlutiltest/testMlAssert.cxx
  PROPERTIES COMPILE_OPTIONS -Werror=format)

add_library(mlutiltest SHARED
  libmlutiltest/libmlutiltest.cxx
  libmlutiltest/testMlAssert.cxx
  libmlutiltest/testMlDebug.cxx
  libmlutiltest/testLogFile.cxx
  libmlutiltest/testMlLog.cxx
  libmlutiltest/testMlTrace.cxx
  libmlutiltest/testMleArray.cxx
  libmlutiltest/testMleDsoLoader.cxx
  libmlutiltest/testMlTime.cxx
  libmlutiltest/testMlUnique.cxx
  libmlutiltest/testMlExpandFilename.cxx
  libmlutiltest/testMlePath.cxx)
target_include_directories(mlutiltest PRIVATE
  $<TARGET_PROPERTY:GTest::gtest,INTERFACE_INCLUDE_DIRECTORIES>)

# The unit test runner.
# The libraries that the tests of MleDSOLoader load, named as the Linux CMake
# builds of mle-parts name them: a Debug library with the postfix d
# (DsoDebugClassd.so, libDsoLibDebugClassd.so) and one without it. They are
# built in dso/, which is not on the default search path.
set(MLUTIL_DSO_DIR ${CMAKE_CURRENT_BINARY_DIR}/dso)
foreach(dso DsoDebugClass DsoLibDebugClass DsoPlainClass)
  add_library(${dso} MODULE dso/${dso}.cxx)
  set_target_properties(${dso} PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY ${MLUTIL_DSO_DIR})
endforeach()
set_target_properties(DsoDebugClass PROPERTIES OUTPUT_NAME DsoDebugClassd)
set_target_properties(DsoLibDebugClass PROPERTIES OUTPUT_NAME DsoLibDebugClassd PREFIX "lib")
target_compile_definitions(mlutiltest PRIVATE MLUTIL_DSO_DIR="${MLUTIL_DSO_DIR}")

# The Debug library of mle-core-util (libmlutild) looks for the postfix d.
get_filename_component(MLUTIL_NAME ${MLUTIL_LIBRARY} NAME_WE)
if (MLUTIL_NAME STREQUAL "libmlutild")
  target_compile_definitions(mlutiltest PRIVATE MLUTIL_IS_DEBUG)
endif()

add_executable(exampleProgram exampleProgram/exampleProgram.cxx)
target_link_libraries(exampleProgram
  mlutiltest
  ${MLUTIL_LIBRARY}
  GTest::gtest
  ${CMAKE_DL_LIBS}
  Threads::Threads)

# Run the unit tests with ctest.
add_dependencies(exampleProgram DsoDebugClass DsoLibDebugClass DsoPlainClass)

enable_testing()
add_test(NAME libmlutil-test COMMAND exampleProgram)

# The logging example, built as C with and without MLE_DEBUG.
foreach(example logExample logExampleRelease)
  add_executable(${example} logExample/logExample.c)
  target_link_libraries(${example}
    ${MLUTIL_LIBRARY}
    ${CMAKE_DL_LIBS}
    Threads::Threads)
  add_test(NAME ${example} COMMAND ${example})
  set_tests_properties(${example} PROPERTIES ENVIRONMENT "MLE_DEBUG=title.*")
endforeach()
target_compile_options(logExampleRelease PRIVATE -UMLE_DEBUG)
set_tests_properties(logExample PROPERTIES
  PASS_REGULAR_EXPRESSION "ERROR.*WARN.*INFO.*DEBUG")
set_tests_properties(logExampleRelease PROPERTIES
  PASS_REGULAR_EXPRESSION "ERROR.*WARN.*INFO"
  FAIL_REGULAR_EXPRESSION "DEBUG")

# Tests of the log4cxx backend. Turn this on when libmlutil was built with
# WITH_LOG4CXX.
option(WITH_LOG4CXX "Test the log4cxx backend of the logging API" OFF)
if (WITH_LOG4CXX)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(LOG4CXX REQUIRED IMPORTED_TARGET liblog4cxx)

  # A separate program, because log4cxx is configured for a whole process.
  add_executable(log4cxxTest log4cxxTest/testLog4cxx.cxx)
  target_link_libraries(log4cxxTest
    ${MLUTIL_LIBRARY}
    PkgConfig::LOG4CXX
    GTest::gtest_main
    ${CMAKE_DL_LIBS}
    Threads::Threads)
  add_test(NAME log4cxxTest COMMAND log4cxxTest)

  # A properties file alone, without any code, takes over the output.
  add_test(NAME logExampleProperties COMMAND logExample)
  set_tests_properties(logExampleProperties PROPERTIES
    ENVIRONMENT
      "LOG4CXX_CONFIGURATION=${CMAKE_CURRENT_SOURCE_DIR}/log4cxxTest/log4cxx.properties"
    PASS_REGULAR_EXPRESSION "log4cxx ERROR mle.title - cannot open scene"
    FAIL_REGULAR_EXPRESSION "INFO")
endif()
