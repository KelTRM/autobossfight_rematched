#include<stdio.h>
#include<stdlib.h>
#include<stdarg.h>
#include<string.h>
#include<assert.h>
#include<signal.h>
#include"../../string/strings.h"

void ConcatTest(char *str1, char *str2);
void MergeTest(int Count, ...);

int main(void) {
	ConcatTest("Hello,", " World!");
	ConcatTest("foo", "bar");
	return 0;
}

void ConcatTest(char *str1, char *str2) {
	String_t String1 = Str_ToString(str1);
	String_t String2 = Str_ToString(str2);

	String_t Result = Str_Concat(&String1, &String2);

	char *StrResult = Str_FromString(&Result);
	if (StrResult == NULL) {
		raise(SIGABRT);
		exit(-1);
	}

	char *Actual = malloc(strlen(str1) + strlen(str2) + 1);
	if (Actual == NULL) {
		raise(SIGABRT);
		exit(-1);
	}

	strcpy(Actual, str1);
	strcat(Actual, str2);

	assert(strcmp(Actual, StrResult) == 0);

	free(StrResult);
//	free(Actual);

	Str_DeleteString(&Result);
	Result = Str_Merge(2, &String1, &String2);

	StrResult = Str_FromString(&Result);
	if (StrResult == NULL) {
		raise(SIGABRT);
		exit(-1);
	}

	assert(strcmp(Actual, StrResult) == 0);

	Str_DeleteString(&Result);
	free(StrResult);

	Str_DeleteString(&String1);
	Str_DeleteString(&String2);

	Result = Str_Merge(2, str1, str2);
	StrResult = Str_FromString(&Result);

	assert(strcmp(Actual, StrResult) == 0);

	Str_DeleteString(&Result);
	free(StrResult);

	free(Actual);
}
