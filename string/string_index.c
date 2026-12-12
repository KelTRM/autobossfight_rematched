#include"strings.h"

Codepoint_t Str_AtIndex(String_t *str, size_t idx) {
	if (str == NULL) return 0;
	if (str->Chars == NULL) return 0;
	if (idx >= str->Length) return 0;

	return str->Chars[idx];
}
