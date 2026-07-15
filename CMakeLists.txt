cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(VaultCodes VERSION 1.0.0)

# Collect every source file under src/
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    src/*.hpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

# $GEODE_SDK must be set in the environment (standard Geode CLI setup)
if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find the Geode SDK! Please set the GEODE_SDK env-var.")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})
