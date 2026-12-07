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

CPMAddPackage(
	NAME luaJIT
	GITHUB_REPOSITORY LuaJIT/LuaJIT
	GIT_TAG b82d612fe6d4d9901e63cb9fb9d7ddd201b03180
	DOWNLOAD_ONLY TRUE
)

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

add_dependencies(${PROJECT_NAME} libluajit)
target_include_directories(${PROJECT_NAME} PRIVATE ${luajit-cmake_BINARY_DIR})

target_link_libraries(${PROJECT_NAME} luajit::lib luajit::header)