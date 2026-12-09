#include<stdlib.h>
#include<string.h>
#include"transformation.h"
#include"color/color.h"

String_t GetTransformationNameStr(Transformation_t *NameStr) {
	if (NameStr->DisplayString.Chars != NULL)
		return NameStr->DisplayString;

	Color_t FormColor = GetColorFromHex(NameStr->FormColor);

	char *ColorStr = GetColor(38, FormColor);
	char *ClearStr = GetClearColorStr();

//	char *Buffer = malloc(1+strlen(ColorStr) +
//				      strlen(ClearStr) +
//				      strlen(NameStr->TransformationName));

	// would return TransformationName, but could result in accidentally freeing it
//	if (Buffer == NULL) return Str_CreateString();

	String_t Result = Str_Merge(3, ColorStr, NameStr->TransformationName, ClearStr);
//	strcpy(Buffer, ColorStr);
//	strcat(Buffer, NameStr->TransformationName);
//	strcat(Buffer, ClearStr);

	free(ColorStr);
	
//	NameStr->DisplayString = Buffer;
	NameStr->DisplayString = Result;

	return Result;
}
