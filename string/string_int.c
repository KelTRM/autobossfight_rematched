#include<stdlib.h>
#include<ctype.h>
#include"../utils/array_len.h"
#include"strings.h"
#include "strtoi.h"

char Digits[] = "0123456789ABCDEF";

size_t CalculateDigitsInNumber(uint64_t n, int Radix) {
	size_t Count = 0;
	do { Count++; } while ((n /= Radix) > 0);
	return Count+((Count-1)/3);
}

//char *IntToStr(uint64_t n) {
String_t Str_IntToStrU64(uint64_t n, int Radix) {
	size_t RequiredDigits = CalculateDigitsInNumber(n, Radix);

	size_t Index = RequiredDigits;
	char *StringifiedNumber = malloc(++RequiredDigits);
//	printf("recieved pointer %p\n", StringifiedNumber);

	size_t DigitCount = 0;
	do {
		//printf("n = %llu; Index = %zu\n", n, Index);
		size_t Digit = n % Radix;
		n /= Radix;

		StringifiedNumber[--Index] = Digit < sizeof(Digits)-1 ?
			Digits[Digit] :
			'?';
		//printf("n = %llu\n", n);
		
		if (Index == 0) break;

		DigitCount++;
		if (DigitCount % 3 == 0) {
			StringifiedNumber[--Index] = ',';
			//DigitCount++;
		}

		if (Index >= RequiredDigits)
			break;
	} while (Index > 0);

	StringifiedNumber[RequiredDigits-1] = '\0';

	String_t Str = Str_ToString(StringifiedNumber);
	free(StringifiedNumber);

	return Str;
}

Codepoint_t UnicodeWhitespaceChars[] = {
	// charset taken from https://en.wikipedia.org/wiki/Whitespace_character#Unicode
	0x85, 0xA0, 0x1680, 0x2000, 0x2001,
	0x2002, 0x2003, 0x2004, 0x2005, 0x2006,
	0x2007, 0x2008, 0x2009, 0x200A, 0x2028,
	0x2029, 0x202F, 0x205F, 0x3000
};

int Str_IsWhitespace(Codepoint_t Code) {
	if (Code < 0x80) {
		return isspace(Code);
	}

	for (size_t i = 0; i < ArrayLength(UnicodeWhitespaceChars); i++) {
		if (Code == UnicodeWhitespaceChars[i])
			return 1;
	}

	return 0;
}

enum ParseState {
	PS_START,
//	PS_START_NUM,
	PS_BASE,
	PS_READ,
};

enum ParseErr {
	E_NONE,
	E_OOB,
	E_INVAL
};

int Charmap[255] = {
	['0']=0x0,
	['1']=0x1,
	['2']=0x2,
	['3']=0x3,
	['4']=0x4,
	['5']=0x5,
	['6']=0x6,
	['7']=0x7,
	['8']=0x8,
	['9']=0x9,
	['A']=0xA,
	['B']=0xB,
	['C']=0xC,
	['D']=0xD,
	['E']=0xE,
	['F']=0xF,
};

int AddOverflows(uint64_t a, uint64_t b) {
	if (a+b < a) return 1;
	return 0;
}

int MultOverflows(uint64_t a, uint64_t b) {
	if (a != 0 && (a*b) / a != b) return 1;
	return 0;
}

uint64_t Str_ToAster(String_t *Text, String_t *Leftover, int *Err, int *Sign) {
	*Sign = 1;
	int Base = 10; // >0 for positive, <0 for negative

	uint64_t Result = 0;

	int c = 1;

	if (Text == NULL) return 0;

	enum ParseState State = PS_START;
	for (size_t i = 0; i < Text->Length && c; i++) {
		Codepoint_t ch = Text->Chars[i];
		switch (State) {
			case PS_START:
				if (Str_IsWhitespace(ch))
					break;

				if (ch == '-') {
//					Base = -Base;
					*Sign = -1;
					break;
				}
				if (ch == '+') break;

				if (isascii(ch) && isdigit(ch)) {
					if (ch == '0') State = PS_BASE;
					else { State = PS_READ; i--; }
				}

				break;

			case PS_BASE:
				if (ch == 'x' || ch == 'X') {
					Base = 16;
				} else {
					Base = 8;
					i--;
				}

				State = PS_READ;
				break;

			case PS_READ:
				if (!isxdigit(ch)) {
					c = 0;
					break;
				}

				char chr = ch;
				if (MultOverflows(Result, Base)) c = 0;
				Result *= Base;

				int Val = Charmap[(int)chr];
				
				if (AddOverflows(Result, Val)) c = 0;
				Result += Val;

				if (c == 0) *Err = E_OOB;
				if (Val > Base) {
					c = 0;
					*Err = E_INVAL;
				}

				break;
		}
	}

	if (*Err == E_NONE)
		return Result;
	else
		return 0;
}

uint64_t Str_ToU64(String_t *Text, String_t *Left) {
	int Err=E_NONE, Sign=0;
	uint64_t n = Str_ToAster(Text, Left, &Err, &Sign);

	if (Sign < 0) return 0;
	if (Err != E_NONE) return 0;

	return n;
}

uint32_t Str_ToU32(String_t *Text, String_t *Left) {
	uint64_t n = Str_ToU64(Text, Left);
	if (n > UINT32_MAX)
		return 0;

	return n;
}

uint16_t Str_ToU16(String_t *Text, String_t *Left) {
	uint64_t n = Str_ToU64(Text, Left);
	if (n > UINT16_MAX)
		return 0;

	return n;
}

uint8_t Str_ToU8(String_t *Text, String_t *Left) {
	uint64_t n = Str_ToU64(Text, Left);
	if (n > UINT8_MAX)
		return 0;

	return n;
}

int64_t Str_ToS64(String_t *Text, String_t *Left) {
	int Err=E_NONE, Sign=0;
	uint64_t n = Str_ToAster(Text, Left, &Err, &Sign);

	if (n > INT64_MAX + (Sign > 0 ? 0 : 1)) return 0; // extra complexity since INT64_MIN is 1 less than -INT64_MAX
	if (Err != E_NONE) return 0;

	return Sign > 0 ? n : -n;
}

int32_t Str_ToS32(String_t *Text, String_t *Left) {
	uint64_t n = Str_ToU64(Text, Left);
	if (n > INT32_MAX)
		return 0;

	return n;
}

int16_t Str_ToS16(String_t *Text, String_t *Left) {
	uint64_t n = Str_ToU64(Text, Left);
	if (n > UINT16_MAX)
		return 0;

	return n;
}

int8_t Str_ToS8(String_t *Text, String_t *Left) {
	uint64_t n = Str_ToU64(Text, Left);
	if (n > UINT8_MAX)
		return 0;

	return n;
}
