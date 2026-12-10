#include <stdio.h>
#include<stdlib.h>
#include"../transformations/transformation.h"
//#include"../ui/strings.h"
#include"../string/strings.h"

//char *GetEntityNameFormDisp(Entity_t *Entity, size_t NamePadding, size_t FormPadding) {
String_t GetEntityNameFormDisp(Entity_t *Entity, size_t NamePadding, size_t FormPadding) {
//	char *NameColoredStr = GetEntityNameStr(Entity);
//	String_t NameColored = Str_ToString(NameColoredStr);
	String_t NameColored = GetEntityNameStr(Entity);

//	free(NameColoredStr);
	
//	size_t ColoredLen = strlen(NameColoredStr);
	size_t NormalLen = strlen(Entity->Name);

	size_t ColoredAdditionalChars = NameColored.Length - NormalLen;

//	char *NameStr = PadRight(NameColoredStr, NamePadding + ColoredAdditionalChars, ' ');
	String_t NameStr = Str_PadRight(&NameColored, NamePadding + ColoredAdditionalChars, ' ');
	Str_DeleteString(&NameColored);
//	free(NameColoredStr);

//	if (NameStr == NULL) return NULL;

	String_t FormString = GetTransformationNameStr(Entity->EntityTransformation);
//	String_t RegularStr = Entity->EntityTransformation->Name;
	
//	if (FormString == NULL) FormString = RegularStr;
//	if (FormString == NULL) {
//		free(NameStr);
//		return NULL;
//		Str_DeleteString(&NameStr);
//		return (String_t){ 0 };
//	}

//	String_t FormStr = Str_ToString(FormString);
//	String_t RegStr = Str_ToString(RegularStr);

	size_t PaddingAmount = (FormString.Length - Entity->EntityTransformation->Name.Length)+FormPadding+2;

//	Str_DeleteString(&RegStr);

//	String_t FormDisp = (String_t){ 0 };

//	char *str = malloc(PaddingAmount+1);
//	if (str == NULL) {
//		FormDisp = Str_ToString("[null]");
//	} else {
//		char *CForm = Str_FromString(&FormString);
//		snprintf(str, PaddingAmount+1, "[%s]", CForm);

//		FormDisp = Str_ToString(str);

//		free(str);
//	}

	String_t FormDisp = Str_Merge(3, "[", &FormString, "]");

	String_t FormDispStr = Str_PadLeft(&FormDisp, PaddingAmount, ' ');
	Str_DeleteString(&FormDisp);
//	char *FormStr = PadLeft(str, PaddingAmount, ' ');

//	char *CName = Str_FromString(&NameStr);
//	char *CForm = Str_FromString(&FormStr);
	
//	size_t len = snprintf(NULL, 0, "%s %s", CForm, CForm);

//	char *str1 = Str_FromString(&FormDispStr);
//	char *str2 = Str_FromString(&NameStr);

//	free(str1);
//	free(str2);

	String_t Str = Str_Merge(3, &NameStr, " ", &FormDispStr);

//	char *Buffer = malloc(len+1);
//	String_t String = (String_t){ 0 };

//	if (Buffer != NULL) {
//
//		snprintf(Buffer, len+1, "%s %s", CName, CForm);
//
//		Str_ToString(Buffer);
//
//		free(Buffer);
//		free(NameStr);
//		free(FormStr);
//	}


//	Str_DeleteString(&FormString);
	Str_DeleteString(&NameStr);
//	free(NameStr);
//	free(FormStr);

	return Str;
}
