cmake_minimum_required(VERSION 3.21)

project(TinyTest
  VERSION 0.1.0
  DESCRIPTION "A very minimal C++ unit testing framework."
  HOMEPAGE_URL "https://github.com/headhunter45/TinyTest"
  LANGUAGES CXX)

# The cpp-utils commit to fetch when the embedding project does not already provide
# CPPUtils::pretty_print.
set(TINYTEST_CPPUTILS_TAG c13c3cf51e923549ba42e4954b3b09e00582244d)

set(tinytest_build_tests_default OFF)
if(PROJECT_IS_TOP_LEVEL)
  include(CTest) # Defines BUILD_TESTING.
  set(tinytest_build_tests_default ${BUILD_TESTING})
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
  if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  endif()
endif()

option(TINYTEST_BUILD_SHARED_LIBS "Build a shared library" OFF)
option(TINYTEST_BUILD_TESTS "Build the TinyTest tests" ${tinytest_build_tests_default})
option(TINYTEST_INSTALL "Generate install rules for TinyTest" ${PROJECT_IS_TOP_LEVEL})
option(TINYTEST_USE_SYSTEM_CPPUTILS "Use an installed CPPUtils instead of downloading it" OFF)
option(TINYTEST_WARNINGS_AS_ERRORS "Treat warnings as errors" ${PROJECT_IS_TOP_LEVEL})

include(FetchContent)

# cpp-utils tests itself with TinyTest, so it may already be part of this build. Reuse its
# targets then: there must only ever be one copy of either library in a program.
if(NOT TARGET CPPUtils::pretty_print)
  if(TINYTEST_USE_SYSTEM_CPPUTILS)
    find_package(CPPUtils REQUIRED)
  else()
    # The installed TinyTest package needs CPPUtils next to it.
    set(CPPUTILS_INSTALL ${TINYTEST_INSTALL})
    set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
    FetchContent_Declare(cpputils
      GIT_REPOSITORY https://github.com/headhunter45/cpp-utils.git
      GIT_TAG ${TINYTEST_CPPUTILS_TAG})
    FetchContent_MakeAvailable(cpputils)
  endif()
endif()

if(TINYTEST_BUILD_SHARED_LIBS)
  add_library(tinytest SHARED tinytest.cpp tinytest.h)
else()
  add_library(tinytest STATIC tinytest.cpp tinytest.h)
endif()
add_library(TinyTest::tinytest ALIAS tinytest)
add_library(tinytest_lib ALIAS tinytest) # The target's old name.

include(GNUInstallDirs)
target_compile_features(tinytest PUBLIC cxx_std_17)
target_include_directories(tinytest PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/tinytest>")
target_link_libraries(tinytest PUBLIC CPPUtils::pretty_print)
if(MSVC)
  # The header prints emoji, so everything including it has to be read as UTF-8.
  target_compile_options(tinytest PUBLIC /utf-8)
endif()
set_target_properties(tinytest PROPERTIES
  VERSION ${PROJECT_VERSION}
  SOVERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
  WINDOWS_EXPORT_ALL_SYMBOLS ON)

function(tinytest_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /wd4100
      $<$<BOOL:${TINYTEST_WARNINGS_AS_ERRORS}>:/WX>)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wno-unused-parameter
      -Wno-sign-compare $<$<BOOL:${TINYTEST_WARNINGS_AS_ERRORS}>:-Werror>)
  endif()
endfunction()
tinytest_set_warnings(tinytest)

if(TINYTEST_BUILD_TESTS)
  enable_testing()
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP ON)
  FetchContent_MakeAvailable(googletest)

  add_executable(tinytest_test tinytest_test.cpp)
  target_link_libraries(tinytest_test PRIVATE TinyTest::tinytest GTest::gtest_main GTest::gmock)
  tinytest_set_warnings(tinytest_test)
  if(MSVC)
    # Some tests run functions that always throw, which makes the code after them unreachable.
    target_compile_options(tinytest_test PRIVATE /wd4702)
  endif()
  add_test(NAME tinytest_test COMMAND tinytest_test)
endif()

if(TINYTEST_INSTALL)
  include(CMakePackageConfigHelpers)
  set(TINYTEST_CMAKE_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/TinyTest")

  install(TARGETS tinytest EXPORT TinyTestTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
  install(FILES tinytest.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/tinytest)
  install(EXPORT TinyTestTargets NAMESPACE TinyTest:: DESTINATION "${TINYTEST_CMAKE_DIR}")
  configure_package_config_file(cmake/TinyTestConfig.cmake.in TinyTestConfig.cmake
    INSTALL_DESTINATION "${TINYTEST_CMAKE_DIR}")
  write_basic_package_version_file(TinyTestConfigVersion.cmake COMPATIBILITY SameMinorVersion)
  install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/TinyTestConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/TinyTestConfigVersion.cmake"
    DESTINATION "${TINYTEST_CMAKE_DIR}")
  configure_file(cmake/tinytest.pc.in tinytest.pc @ONLY)
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/tinytest.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
  install(FILES LICENSE DESTINATION "${CMAKE_INSTALL_DOCDIR}")

  if(PROJECT_IS_TOP_LEVEL)
    set(CPACK_PACKAGE_NAME TinyTest)
    set(CPACK_PACKAGE_VENDOR "Tom Hicks")
    set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
    set(CPACK_PACKAGE_FILE_NAME
      "TinyTest-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
    if(WIN32)
      set(CPACK_GENERATOR ZIP)
    else()
      set(CPACK_GENERATOR TGZ)
    endif()
    include(CPack)
  endif()
endif()
