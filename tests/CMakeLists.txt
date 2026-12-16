# BOSSFIGHT TESTS

enable_testing()

cmake_minimum_required(VERSION 4.0.0)

project(autobossfight_rematched)

add_executable(conv_str)
target_sources(conv_str
	PRIVATE
		string/conversion_test.c
)

target_link_libraries(conv_str
	PUBLIC
		autobossfight_string
)

add_executable(concat_str)
target_sources(concat_str
	PRIVATE
		string/append_test.c
)

target_link_libraries(concat_str
	PUBLIC
		autobossfight_string
)

add_executable(str_int_conv)
target_sources(str_int_conv
	PRIVATE
		string/str_int_conv.c
)

target_link_libraries(str_int_conv
	PUBLIC
		autobossfight_string
)

add_test(NAME conv_str
	COMMAND conv_str)

add_test(NAME concat_str
	COMMAND concat_str)

add_test(NAME str_int_conv
	COMMAND str_int_conv)
