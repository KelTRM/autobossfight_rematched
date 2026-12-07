#include<string.h>
#include"strings.h"

int Str_ReallocStr(String_t *str, size_t Codepoints, int PermitTrimming);

String_t Str_PadLeft(String_t *str, size_t Length, Codepoint_t With) {
//	size_t Length = strlen(str);
//	size_t NewLength = max(n, Length);

	size_t NewLength = max(str->Length, Length);

	// add 1 for null terminator
//	char *NewStr = malloc(NewLength+1);
	String_t New = Str_CreateString();
	Str_ReallocStr(&New, NewLength, 0);
//	if (NewStr == NULL) return NULL;

	size_t StrOffset = NewLength - str->Length;

	for (size_t i = 0; i < NewLength; i++)
		New.Chars[i] = With;

	memcpy(New.Chars + StrOffset, str->Chars, str->Length * sizeof(Codepoint_t));

	New.Length = NewLength;

	return New;
}

String_t Str_PadRight(String_t *str, size_t Length, Codepoint_t With) {
//	size_t Length = strlen(str);
	size_t NewLength = max(Length, str->Length);

	// add 1 for null terminator
//	char *NewStr = malloc(NewLength+1);
//	if (NewStr == NULL) return NULL;
	String_t New = Str_CreateString();
	Str_ReallocStr(&New, NewLength, 0);

	for (size_t i = 0; i < NewLength; i++)
		New.Chars[i] = With;

	memcpy(New.Chars, str->Chars, str->Length * sizeof(Codepoint_t));

	New.Length = NewLength;

//	NewStr[NewLength] = '\0';
//	return NewStr;
	return New;
}


