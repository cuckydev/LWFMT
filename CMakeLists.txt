cmake_minimum_required(VERSION 3.0...4.1.2)

project(LWFMT
	LANGUAGES CXX
)

add_library(LWFMT INTERFACE)

if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.11")
	target_sources(LWFMT INTERFACE
		"include/LWFMT/LWFMT.h"
		"include/LWFMT/Internal/FormatArg.h"
		"include/LWFMT/Internal/FormatInt.h"
		"include/LWFMT/Internal/FormatPointer.h"
		"include/LWFMT/Internal/FormatString.h"
		"include/LWFMT/Internal/InStream.h"
		"include/LWFMT/Internal/OutStream.h"
		"include/LWFMT/Internal/Parse.h"
	)
endif()

target_include_directories(LWFMT INTERFACE "include")
