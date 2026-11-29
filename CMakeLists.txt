cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(SerpentLua VERSION 1.0.0)

# get the necessary tools if running on docker because i cant run these in the github actions
if (EXISTS "/.dockerenv")
	execute_process(
		COMMAND sh -c "apt-get update && apt-get install -y build-essential gcc-multilib g++-multilib libc6-dev-i386"
		COMMAND_ERROR_IS_FATAL ANY
	)

	if (NOT ("${CMAKE_SYSTEM_NAME}" STREQUAL "iOS" OR IOS))
		set(ARCHS "${CMAKE_OSX_ARCHITECTURES}")
	endif()

	if (WIN32)
		foreach(var CMAKE_C_FLAGS CMAKE_CXX_FLAGS)
			string(REPLACE "\"" "" ${var} ${${var}})
		endforeach()
	endif()

endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp" "src/internal/*.cpp")

add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_include_directories(${PROJECT_NAME} PUBLIC "include" PRIVATE "include/internal")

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

CPMAddPackage(
	NAME luaJIT
	GITHUB_REPOSITORY LuaJIT/LuaJIT
	GIT_TAG b82d612fe6d4d9901e63cb9fb9d7ddd201b03180
	DOWNLOAD_ONLY TRUE
)

# i hate luajit
# i feel like these two should run even when not compiling in docker (i mean who builds any platform outside docker or github actions)
if(IOS AND NOT ARCHS)
	set(ARCHS arm64)
	set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} -target arm64-apple-ios14.0")
endif()
if(NOT COMMAND set_xcode_property)
	function(set_xcode_property TARGET XCODE_PROPERTY XCODE_VALUE)
		set_property(TARGET ${TARGET} PROPERTY XCODE_ATTRIBUTE_${XCODE_PROPERTY} ${XCODE_VALUE})
	endfunction()
endif()
set(LUAJIT_DIR "${luaJIT_SOURCE_DIR}")
set(LUAJIT_DISABLE_JIT OFF CACHE BOOL "" FORCE)
set(DISABLE_JIT OFF CACHE BOOL "" FORCE)
add_compile_definitions(LUAJIT_ENABLE_JIT=1)
CPMAddPackage(
    NAME luajit-cmake
    GITHUB_REPOSITORY zhaozg/luajit-cmake
    GIT_TAG f0f1650127ba9d6c0efdea49b38c21d3902030d0
)

CPMAddPackage(
	NAME sol2
	GITHUB_REPOSITORY ThePhD/sol2
	VERSION 3.5.0 # wonder who taught it was a good idea to not make the actual latest version the latest version!
)
target_include_directories(${PROJECT_NAME} PRIVATE ${sol2_SOURCE_DIR}/include)

add_dependencies(${PROJECT_NAME} libluajit)
target_include_directories(${PROJECT_NAME} PRIVATE ${luajit-cmake_BINARY_DIR})

target_link_libraries(${PROJECT_NAME} luajit::lib luajit::header)

setup_geode_mod(${PROJECT_NAME})
