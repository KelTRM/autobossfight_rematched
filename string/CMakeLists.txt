cmake_minimum_required(VERSION 4.0.0)

project(autobossfight_rematched)

add_library(autobossfight_string)

target_sources(autobossfight_string
	PRIVATE
		parse_codepoint.c
		string_alloc.c
		string_append.c
		string_pad.c
		string_int.c
		string_slice.c
		bits.c
)
