cmake_minimum_required(VERSION 3.25)

project(chronos
  VERSION 0.1.0
  DESCRIPTION "ChronOS - a modern C++23 tiny RTOS kernel experiment"
  LANGUAGES CXX
)

# Export compile commands for clangd / nvim LSP
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(CHRONOS_BUILD_APPS "Build demo apps" ON)
option(CHRONOS_BUILD_TESTS "Build tests" ON)
option(CHRONOS_ENABLE_WARNINGS "Enable strict warnings" ON)
option(CHRONOS_ENABLE_SANITIZERS "Enable sanitizers (Debug only)" ON)
option(CHRONOS_ENABLE_LTO "Enable LTO/IPO in Release" ON)

# C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library target
add_library(chronos STATIC
  src/chronos.cpp
)
add_library(chronos::chronos ALIAS chronos)

target_include_directories(chronos
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Version header generation
configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/include/chronos/version.hpp.in
  ${CMAKE_CURRENT_BINARY_DIR}/generated/chronos/version.hpp
  @ONLY
)
target_include_directories(chronos PUBLIC ${CMAKE_CURRENT_BINARY_DIR}/generated)

# Reasonable compile features (also helps IDEs)
target_compile_features(chronos PUBLIC cxx_std_23)

# Warnings / sanitizers / LTO
if (CHRONOS_ENABLE_WARNINGS)
  include(cmake/Warnings.cmake)
  chronos_enable_warnings(chronos)
endif()

if (CHRONOS_ENABLE_SANITIZERS)
  include(cmake/Sanitizers.cmake)
  chronos_enable_sanitizers(chronos)
endif()

if (CHRONOS_ENABLE_LTO)
  include(CheckIPOSupported)
  check_ipo_supported(RESULT _ipo_ok OUTPUT _ipo_err)
  if (_ipo_ok)
    set_property(TARGET chronos PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
  endif()
endif()

# Nice: define debug macro
target_compile_definitions(chronos
  PUBLIC
    $<$<CONFIG:Debug>:CHRONOS_DEBUG=1>
)

# Apps / Tests
if (CHRONOS_BUILD_APPS)
  add_subdirectory(apps/demo)
endif()

if (CHRONOS_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
