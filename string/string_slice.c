#include"../debug/debug.h"
#include"strings.h"
#include"../utils/min_max.h"

String_t Str_Slice(String_t *str, size_t first, size_t last) {
	String_t Slice = Str_CreateString();
	Slice.Chars = str->Chars + first;
//	Slice.Length = min(max(first, last) - min(first, last), Slice.Length - min(first, last));	// fucking mess
	first = clamp(first, 0, str->Length);
	last = clamp(last, 0, str->Length);
	Slice.Length = max(first, last) - min(first, last);	// much better
	return Slice;
}
