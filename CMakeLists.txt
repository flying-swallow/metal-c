# SPDX-License-Identifier: GPL-2.0-or-later

cmake_minimum_required(VERSION 3.24)

# Must be set before project(), which probes the compiler with it. Metal
# requires 10.13; leave whatever the consumer already chose alone.
if(NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET)
  set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13"
      CACHE STRING "Minimum macOS deployment version")
endif()

project(metal-c
  VERSION 0.1.0
  DESCRIPTION "Thin typed C bindings for Metal / Foundation / QuartzCore"
  LANGUAGES C)

# These bindings talk to the Objective-C runtime and link Metal, QuartzCore and
# Foundation. There is no meaningful non-Apple configuration, so fail loudly
# rather than configure into something that cannot build.
if(NOT APPLE)
  message(FATAL_ERROR
    "metal-c targets Apple platforms only (Metal is macOS/iOS-only). "
    "Current CMAKE_SYSTEM_NAME: ${CMAKE_SYSTEM_NAME}")
endif()

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(METALC_BUILD_TESTS "Build the metal-c test suite"      ${PROJECT_IS_TOP_LEVEL})
option(METALC_INSTALL     "Generate metal-c install rules"    ${PROJECT_IS_TOP_LEVEL})
option(METALC_WERROR      "Treat compiler warnings as errors" OFF)

# Only impose global policy when we own the build; as a subproject the caller
# decides.
if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_C_STANDARD 11)
  set(CMAKE_C_STANDARD_REQUIRED ON)
  set(CMAKE_POSITION_INDEPENDENT_CODE ON)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
  if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
  endif()
endif()

# ---------------------------------------------------------------------------
# Library
# ---------------------------------------------------------------------------
# STATIC/SHARED deliberately unspecified: BUILD_SHARED_LIBS governs.
add_library(metal_c
  src/internal.c
  src/foundation.c
  src/metal.c
  src/quartzcore.c)
add_library(metal::c ALIAS metal_c)

set_target_properties(metal_c PROPERTIES
  OUTPUT_NAME            metal-c
  EXPORT_NAME            c
  VERSION                ${PROJECT_VERSION}
  SOVERSION              ${PROJECT_VERSION_MAJOR}
  C_VISIBILITY_PRESET    hidden
  # The selector cache in src/internal.h is a statement expression, so this
  # translation unit needs GNU extensions. Set on the target rather than
  # globally so a consuming project's own policy is untouched.
  C_EXTENSIONS           ON)

target_compile_features(metal_c PUBLIC c_std_11)

target_include_directories(metal_c
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include>
  PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src)

# Resolved as imported paths rather than raw `-framework` flags so the exported
# target works for consumers of the installed package.
find_library(MTLC_FW_METAL      Metal      REQUIRED)
find_library(MTLC_FW_QUARTZCORE QuartzCore REQUIRED)
find_library(MTLC_FW_FOUNDATION Foundation REQUIRED)
find_library(MTLC_LIB_OBJC      objc       REQUIRED)
mark_as_advanced(MTLC_FW_METAL MTLC_FW_QUARTZCORE MTLC_FW_FOUNDATION
                 MTLC_LIB_OBJC)

# PRIVATE is correct for both link types: for a static library CMake still
# forwards these to consumers wrapped in $<LINK_ONLY:...>.
target_link_libraries(metal_c PRIVATE
  ${MTLC_FW_METAL}
  ${MTLC_FW_QUARTZCORE}
  ${MTLC_FW_FOUNDATION}
  ${MTLC_LIB_OBJC})

if(PROJECT_IS_TOP_LEVEL)
  # No -Wpedantic: the statement expressions and the objc_msgSend function
  # pointer casts are deliberate clang extensions, not accidents.
  target_compile_options(metal_c PRIVATE
    -Wall -Wextra
    $<$<BOOL:${METALC_WERROR}>:-Werror>)
endif()

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
if(METALC_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

# ---------------------------------------------------------------------------
# Install / export
# ---------------------------------------------------------------------------
if(METALC_INSTALL)
  include(GNUInstallDirs)
  include(CMakePackageConfigHelpers)

  install(TARGETS metal_c
    EXPORT metal-cTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

  install(DIRECTORY include/metal-c
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h")

  install(EXPORT metal-cTargets
    NAMESPACE metal::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/metal-c)

  configure_package_config_file(
    ${CMAKE_CURRENT_LIST_DIR}/cmake/metal-c-config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/metal-c-config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/metal-c)

  write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/metal-c-config-version.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)

  install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/metal-c-config.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/metal-c-config-version.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/metal-c)
endif()

# ---------------------------------------------------------------------------
# Summary
# ---------------------------------------------------------------------------
if(PROJECT_IS_TOP_LEVEL)
  message(STATUS "metal-c ${PROJECT_VERSION}")
  message(STATUS "  build type ......... ${CMAKE_BUILD_TYPE}")
  message(STATUS "  shared library ..... ${BUILD_SHARED_LIBS}")
  message(STATUS "  deployment target .. ${CMAKE_OSX_DEPLOYMENT_TARGET}")
  message(STATUS "  architectures ...... ${CMAKE_OSX_ARCHITECTURES}")
  message(STATUS "  tests .............. ${METALC_BUILD_TESTS}")
  message(STATUS "  install rules ...... ${METALC_INSTALL}")
endif()
