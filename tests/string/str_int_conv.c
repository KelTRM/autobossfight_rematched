#include"../../string/strings.h"
#include<stdio.h>
#include<stdlib.h>
#include<assert.h>

void AssertStrUnsigned(char *Txt, uint64_t Value);

int main() {
	AssertStrUnsigned("10", 10);
	AssertStrUnsigned("0x10", 0x10);
	AssertStrUnsigned("010", 8);
	AssertStrUnsigned("0xFFFFFFFFFFFFFFFF0", 0);
}

void AssertStrUnsigned(char *Txt, uint64_t Value) {
	String_t From = Str_ToString(Txt);
	printf("%s ", Txt);
	assert(Str_ToU64(&From, NULL) == Value);
	
	unsigned long True = strtoul(Txt, NULL, 0);
	printf("True value: %lu\n", True);

	Str_DeleteString(&From);
}
