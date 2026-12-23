#	SPDX-FileCopyrightText: (c) 2026 Jin-Eon Park <greengb@naver.com> <sigma@gm.gist.ac.kr>
#	SPDX-License-Identifier: MIT License
#=========#=========#=========#=========#=========#=========#=========#=========#=========#=========

add_library(Apocrypha_lib INTERFACE)

set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_include_directories(Apocrypha_lib INTERFACE ${INCLUDE_DIR})
target_compile_features(Apocrypha_lib INTERFACE cxx_std_17)

file(
	GLOB_RECURSE INCLUDE_FILES CONFIGURE_DEPENDS
	${INCLUDE_DIR}/*.hpp
)

add_custom_target(Apocrypha_lib_headers SOURCES ${INCLUDE_FILES})
