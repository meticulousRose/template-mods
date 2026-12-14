cmake_minimum_required(VERSION 4.0)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

project({{ escaped_name }})
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Add all source files inside src and external (recursively)
file(GLOB_RECURSE MODULES CONFIGURE_DEPENDS "src/*.cppm" "external/*.cppm")
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp"  "external/*.cpp")

# Set up the mod binary
add_library(${PROJECT_NAME} SHARED ${SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES CXX_SCAN_FOR_MODULES ON)
target_sources(${PROJECT_NAME}
        PRIVATE
        FILE_SET CXX_MODULES TYPE CXX_MODULES
        FILES ${MODULES}
)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

# Set up dependencies, resources, and link Geode.
setup_geode_mod(${PROJECT_NAME})

set_target_properties(${PROJECT_NAME} PROPERTIES DISABLE_PRECOMPILE_HEADERS ON)
target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/external
)
