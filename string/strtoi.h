#pragma once

/*
 * strtoi.h
 * Defines string -> int conversion functions
 *
 * Note: All functions defined in strtoi are compatible with either String_t* or char*
 */

#include<stdint.h>
#include"strings.h"

// Signed

int64_t		Str_ToS64(String_t *Text, String_t *Left);	// Converts a String_t to a 64-bit signed integer
int32_t		Str_ToS32(String_t *Text, String_t *Left);	// Converts a String_t to a 32-bit signed integer
int16_t		Str_ToS16(String_t *Text, String_t *Left);	// Converts a String_t to a 16-bit signed integer
int8_t		Str_ToS8(String_t *Text, String_t *Left);	// Converts a String_t to an 8-bit signed ingeger

// Unsigned

uint64_t	Str_ToU64(String_t *Text, String_t *Left);	// Converts a String_t to a 64-bit unsigned integer
uint32_t	Str_ToU32(String_t *Text, String_t *Left);	// Converts a String_t to a 32-bit unsigned integer
uint16_t	Str_ToU16(String_t *Text, String_t *Left);	// Converts a String_t to a 16-bit unsigned integer
uint8_t		Str_ToU8(String_t *Text, String_t *Left);	// Converts a String_t to an 8-bit unsigned integer
