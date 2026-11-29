#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<assert.h>
#include"../string/strings.h"

void EquivalenceTest(const char *Original);

int main(void) {
	EquivalenceTest("Hello, World!\n");
	EquivalenceTest("foobar\n");
	EquivalenceTest("UNICODE GALORE 💀漢字もいくつか混ぜてみて。😶‍🌫️\n");

	return 0;
}

void EquivalenceTest(const char *Original) {
	printf("EquivalenceTest(%s)\n", Original);
	String_t str = Str_ToString(Original);
	char *From = Str_FromString(&str);

	assert(strcmp(Original, From) == 0);

	Str_DeleteString(&str);
	free(From);
}
