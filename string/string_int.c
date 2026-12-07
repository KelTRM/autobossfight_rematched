#include<stdlib.h>
#include"strings.h"

char Digits[] = "0123456789ABCDEF";

size_t Rdx_CalculateDigitsInNumber(uint64_t n, int Radix) {
	size_t Count = 0;
	do { Count++; } while ((n /= Radix) > 0);
	return Count+((Count-1)/3);
}

//char *IntToStr(uint64_t n) {
String_t Str_IntToStrU64(uint64_t n, int Radix) {
	size_t RequiredDigits = Rdx_CalculateDigitsInNumber(n, Radix);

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


