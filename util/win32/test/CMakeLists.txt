# Unit tests of mlutil for Windows 11, built with Visual Studio 2022 or later.
# See README.md for how to build and run them.

cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

project(mlutil-test VERSION 1.0.0 LANGUAGES C CXX)

if (NOT WIN32 OR NOT MSVC)
  message(FATAL_ERROR "These tests are for Windows. The Linux tests are in util/linux/test.")
endif()
if (NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "mlutil is built for x64. Configure with -A x64.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CONFIGURATION_TYPES Debug Release CACHE STRING "" FORCE)

# util.vcxproj links the C runtime statically. The tests must use the same one,
# because they share its environment and heap with mlutil.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# The tests run against the static mlutil, which util.vcxproj installs into
# MLE_ROOT: mlutild.lib for Debug and mlutil.lib for Release.
set(MLE_ROOT "$ENV{MLE_ROOT}" CACHE PATH "The Magic Lantern installation to test")
file(TO_CMAKE_PATH "${MLE_ROOT}" root)
set(MLUTIL_DIR ${root}/lib64/tools)
if (NOT EXISTS ${MLUTIL_DIR}/mlutil.lib AND NOT EXISTS ${MLUTIL_DIR}/mlutild.lib)
  message(FATAL_ERROR
    "Could not find mlutil in '${MLUTIL_DIR}'. "
    "Set MLE_ROOT, and build util/win32/build/msvc17/mleutil.sln first.")
endif()
message(STATUS "Using mlutil in ${MLUTIL_DIR}")

include(FetchContent)
set(gtest_force_shared_crt OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
  GIT_SHALLOW ON)
FetchContent_MakeAvailable(googletest)

add_library(mlutil INTERFACE)
target_include_directories(mlutil INTERFACE ../include ../../common/include)
target_compile_definitions(mlutil INTERFACE
  _WINDOWS
  MLE_NOT_UTIL_DLL
  MLE_DEBUG
  NOMINMAX
  _CRT_SECURE_NO_WARNINGS
  _CRT_NONSTDC_NO_WARNINGS)
target_link_libraries(mlutil INTERFACE
  ${MLUTIL_DIR}/mlutil$<$<CONFIG:Debug>:d>.lib
  psapi)

# These tests hold for every platform, so the Linux sources are compiled as
# they are. compat/unistd.h stands in for the POSIX functions they use.
set(linux_tests ../../linux/test/libmlutiltest)
set(shared_tests
  ${linux_tests}/testMlDebug.cxx
  ${linux_tests}/testMlExpandFilename.cxx
  ${linux_tests}/testMlLog.cxx
  ${linux_tests}/testMlTime.cxx
  ${linux_tests}/testMlTrace.cxx
  ${linux_tests}/testMlUnique.cxx
  ${linux_tests}/testMleArray.cxx)
set_source_files_properties(${shared_tests} PROPERTIES
  COMPILE_OPTIONS "/FIunistd.h")

add_executable(mlutilTest
  ${shared_tests}
  mlutiltest/testLogFile.cxx
  mlutiltest/testMlAssert.cxx
  mlutiltest/testMlGetopt.cxx
  mlutiltest/testMlItoa.cxx
  mlutiltest/testMlReadFile.cxx
  mlutiltest/testMleDsoLoader.cxx
  mlutiltest/testMleTemplate.cxx
  mlutiltest/testMleWin32Path.cxx)
target_include_directories(mlutilTest PRIVATE compat)
target_link_libraries(mlutilTest PRIVATE mlutil GTest::gtest_main)

# DLLs for the tests of MleDSOLoader, outside the default search path: a Debug
# one with the postfix d (DsoDebugClassd.dll), and one without it.
foreach(dso DsoDebugClass DsoPlainClass)
  add_library(${dso} MODULE dso/DsoClass.cxx)
  target_compile_definitions(${dso} PRIVATE DSO_CLASS=${dso})
  set_target_properties(${dso} PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/dso/$<CONFIG>)
  add_dependencies(mlutilTest ${dso})
endforeach()
set_target_properties(DsoDebugClass PROPERTIES OUTPUT_NAME DsoDebugClassd)
target_compile_definitions(mlutilTest PRIVATE
  MLUTIL_DSO_DIR="${CMAKE_CURRENT_BINARY_DIR}/dso/$<CONFIG>")

enable_testing()
add_test(NAME mlutil-test COMMAND mlutilTest)

# The logging example, built as C with and without MLE_DEBUG.
foreach(example logExample logExampleRelease)
  add_executable(${example} ../../linux/test/logExample/logExample.c)
  target_link_libraries(${example} PRIVATE mlutil)
  add_test(NAME ${example} COMMAND ${example})
  set_tests_properties(${example} PROPERTIES ENVIRONMENT "MLE_DEBUG=title.*")
endforeach()
target_compile_options(logExampleRelease PRIVATE /UMLE_DEBUG)
set_tests_properties(logExample PROPERTIES
  PASS_REGULAR_EXPRESSION "ERROR.*WARN.*INFO.*DEBUG")
set_tests_properties(logExampleRelease PROPERTIES
  PASS_REGULAR_EXPRESSION "ERROR.*WARN.*INFO"
  FAIL_REGULAR_EXPRESSION "DEBUG")
