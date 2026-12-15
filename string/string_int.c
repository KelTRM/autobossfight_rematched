#include<stdlib.h>
#include<ctype.h>
#include"../utils/array_len.h"
#include"strings.h"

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
	PS_START_NUM,
	PS_BASE,
	PS_READ,
};

int64_t Str_ToS64(String_t *Text, String_t *Leftover) {
	int Base = 10; // >0 for positive, <0 for negative

	if (Text == NULL) return 0;

	enum ParseState State = PS_START;
	for (size_t i = 0; i < Text->Length; i++) {
		Codepoint_t ch = Text->Chars[i];
		switch (State) {
			case PS_START:
				if (Str_IsWhitespace(ch))
					break;

				if (ch == '-') {
					Base = -Base;
					break;
				}
				if (ch == '+') break;

				if (isascii(ch) && isdigit(ch)) {
					if (ch == '0') State = PS_BASE;
					else { ; }
				}

			case PS_START_NUM:
				break;

			case PS_BASE:
				if (ch == 'x') {
					
				}

			case PS_READ:

		}
	}
}
