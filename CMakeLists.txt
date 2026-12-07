cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(SerpentLua VERSION 2.0.0)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_include_directories(${PROJECT_NAME} PUBLIC "include")

if(PROJECT_IS_TOP_LEVEL)
	target_compile_definitions(${PROJECT_NAME} PRIVATE YELLOWCAT98_SERPENTLUA_EXPORTING)
endif()

if (NOT DEFINED ENV{GEODE_SDK})
	message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
	message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

set(GEODE_BUNDLE_PDB ON)
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

include(cmake/SerpentLua/SerpentLua.cmake)

CPMAddPackage(
	NAME sol2
	GITHUB_REPOSITORY ThePhD/sol2
	VERSION 3.5.0 # wonder who taught it was a good idea to not make the actual latest version the latest version!
)
target_include_directories(${PROJECT_NAME} PRIVATE ${sol2_SOURCE_DIR}/include)

setup_geode_mod(${PROJECT_NAME})
