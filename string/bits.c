#include<stdlib.h>
#include<stdint.h>

#if __STDC_VERSION__ >= 202311L

#define USE_STD_BIT
#include<stdbit.h>

#endif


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

