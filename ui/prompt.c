#include<stdio.h>
#include<stdlib.h>
#include"ui.h"

// Prompts user for input.
// Result - String of user input of arbitrary length. Must be freed
// EchoToBuffer - Echos result to buffer if true.
String_t Prompt(void *StrPrompt, int EchoToBuffer) {
	size_t Length = 0;
//	char *CurrentBuffer = malloc(Length+1);

	String_t Result = Str_CreateString();
	if (StrPrompt == NULL)
		return Result;

	String_t Prompt;
	if (((String_t*)StrPrompt)->StringIndicator != 0xFF)
		Prompt = Str_ToString(StrPrompt);
	else
		Prompt = Str_Copy(StrPrompt);

//		goto nullbuffer;

	//fflush(stdin);
	
	char *cstr = Str_FromString(&Prompt);
	printf("%s ", cstr);
	free(cstr);

	Str_DeleteString(&Prompt);

//	CurrentBuffer[0] = 0;

	char ch;
	do {
		ch = getchar();
		if (ch == '\r' || ch == '\n') continue;

		Length++;
//		char *NewBuffer = realloc(CurrentBuffer, Length+1);
		int res = Str_ReallocStr(&Result, Result.Length + 1, 0);

//		if (NewBuffer == NULL)
//			goto nullbuffer;
		if (res != 0)
			return Result;

//		NewBuffer[Length-1] = ch;
//		NewBuffer[Length] = 0;
		Result.Chars[Result.Length++] = ch;

//		CurrentBuffer = NewBuffer;
	} while (ch != '\n');

	if (EchoToBuffer != 0) {
		RefreshScreen();
		cstr = Str_FromString(&Result);
		printf("%s", cstr);
		free(cstr);
	}

//	*Result = CurrentBuffer;

	return Result;

//nullbuffer:
//	printf("Recieved null on Prompt.");
//	if (CurrentBuffer != NULL)
//		free(CurrentBuffer);
//	*Result = NULL;
}
