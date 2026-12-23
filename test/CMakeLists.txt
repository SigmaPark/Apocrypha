#	SPDX-FileCopyrightText: (c) 2026 Jin-Eon Park <greengb@naver.com> <sigma@gm.gist.ac.kr>
#	SPDX-License-Identifier: MIT License
#=========#=========#=========#=========#=========#=========#=========#=========#=========#=========

set(BUILD_HOW2USE_TEST_PROJ OFF CACHE BOOL "Build How2use guide project" FORCE)

include(FetchContent)

FetchContent_Declare(
	How2use
	GIT_REPOSITORY https://github.com/SigmaPark/How2use.git
	GIT_TAG v2.4.0
)

FetchContent_MakeAvailable(How2use)


if(MSVC)
	add_definitions(-D_WINDOWS_SOLUTION_)

	add_compile_options(/Zc:__cplusplus)
	add_definitions(-DUNICODE)
	add_definitions(-D_UNICODE)
endif()

if(UNIX)
	add_definitions(-D_POSIX_SOLUTION_)

	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")
endif()

file(
	GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
	${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/*.hpp
)

add_executable(Apocrypha_Test ${SRC_FILES})

target_link_libraries(Apocrypha_Test PRIVATE Apocrypha_lib How2use_lib)

target_compile_options(
	Apocrypha_Test PRIVATE
	$<$<CXX_COMPILER_ID:MSVC>:
		/permissive-; /W4; /WX; /source-charset:utf-8;
	>
)
