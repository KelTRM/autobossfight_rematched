#include"strings.h"
#include"bits.h"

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
