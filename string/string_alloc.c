#include<stdbool.h>
#include<stdlib.h>
#include<string.h>
#include"strings.h"

#if __STDC_VERSION__ >= 202311L

#define USE_STD_BIT
#include<stdbit.h>

#endif

int Str_ReallocStr(String_t *str, size_t Codepoints, int PermitTrimming);
Codepoint_t ParseCodepoint(const char *str, size_t *Length);

size_t CountByteLeadingOnes(uint8_t Byte) {
#ifdef USE_STD_BIT
	return stdc_leading_ones(Byte);
#endif

	size_t Count = 0;
	while ((Byte & 0x80) != 0) {
		Count++;
		Byte <<= 1;
	}

	return Count;
}

size_t CountRequiredBits(uint64_t n) {
#ifdef USE_STD_BIT
	return stdc_bit_width(n);
#endif

	size_t Count = 0;
	while (n > 0) { n >>= 1; Count++; }
	return Count;
}

String_t Str_CreateString(void) {
	return (String_t){
		.StringIndicator=0xFF,
		.CodepointsAllocated=0,
		.Chars=NULL,
		.Length=0
	};
}

String_t Str_ToString(const char *str) {
	if (str == NULL) return (String_t){ 0 };
	String_t String = Str_CreateString();

	// todo: convert UTF-8 string to list of codepoints
	
	Codepoint_t Code = 0;
	size_t Length = 0;

	while (*str != '\0') {
		size_t Ones = CountByteLeadingOnes(*str);

		if (Ones == 0) {
			Code = *str;
			Length = 1;
		} else {
			Code = ParseCodepoint(str, &Length);
		}

		// append codepoint
		int Result = Str_ReallocStr(&String,
				String.Length+1,
				0);
		if (Result < 0) {
			Str_DeleteString(&String);
			return (String_t){ 0 };
		}

		String.Chars[String.Length++] = Code;
		str += Length;
	}

	return String;
}

char *Str_FromString(String_t *str) {
	if (str == NULL) return NULL;

	// todo: convert list of codepoints to UTF-8 string

	char *String = malloc(1);
	if (String == NULL) return NULL;
	String[0] = 0;
	size_t Length = 0;

	char Temp[5] = { 0 };	// for storing under-construction chars
	
	for (size_t i = 0; i < str->Length; i++) {
		Codepoint_t ch = str->Chars[i] & 0x1FFFFF;
		size_t TempLen = 0;
		if (ch < 0x80) {
			Temp[0] = (char)ch;
			Temp[1] = 0;

			TempLen = 1;
		} else {
			size_t BitsInCodepoint = CountRequiredBits(ch);

			// lookup table would be best for byte count, but i'm too lazy to build one
			size_t Bytes = BitsInCodepoint / 6 + 1;
			uint8_t Bits = BitsInCodepoint % 6;

			if (Bytes + Bits > 7) Bytes++;

			Temp[Bytes] = 0;
			for (int i = Bytes - 1; i >= 0; i--) {
				Temp[i] = 0x80 | (ch & 0x3F);
				ch >>= 6;
			}

			Temp[0] |= ~(0xFF >> Bytes);
			TempLen = Bytes;
		}

		if (TempLen == 0) continue;

		Length += TempLen;

		char *NewStr = realloc(String, Length + 1);
		if (NewStr == NULL) {
			free(String);
			return NULL;
		}
		
		strcat(NewStr, Temp);
		String = NewStr;

	}

	return String;
}

void Str_DeleteString(String_t *str) {
	if (str == NULL) return;

	if (str->Chars != NULL) free(str->Chars);
	str->Length = 0;
}

int Str_ReallocStr(String_t *str, size_t Codepoints, int PermitTrimming) {
	if (str == NULL) return -1;

	if (PermitTrimming == false) {
		if (Codepoints < str->Length)
			return -1;
	}

	Codepoint_t *NewChars = realloc(str->Chars, Codepoints * sizeof(Codepoint_t));
	if (NewChars == NULL) return -1;

	str->Chars = NewChars;
	return 0;
}

Codepoint_t ParseCodepoint(const char *str, size_t *Length) {
	if (str == NULL || Length == NULL) return 0;

	*Length = 0;

	size_t Count = CountByteLeadingOnes(*str);
	uint8_t Keep = 0xFF >> Count;
	Codepoint_t Code = 0;
	
	for (size_t i = 0; i < Count; i++) {
		char ch = str[i];

		if (ch == 0) {
			return Code;
		}

		Code <<= 6;
		Code |= ch & Keep;

		Keep = 0x7F;
		(*Length)++;
	}

	return Code;
}
