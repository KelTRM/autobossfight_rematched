#define USE_STD_STRLEN

#include<stdio.h>
#include<stdlib.h>
#include<alloca.h>
#include<ui.h>
#include"strings.h"
#include"transformation_manager.h"
#include"../utils/sleep.h"
#include"../debug/debug.h"

#define MAX_FORM_DESC		15

Transformation_t *AskTransformation(void) {
	BUFHANDLE MainBuffer = ActiveBuffer;
	BUFHANDLE Buffer = CreateBuffer();

	TransformationIter_t Iterator = OpenTransformationIterator();
	Transformation_t *CurrentTransformation;

	size_t MaxFormLength = 0;

	TransformationID_t MaxID = 0;
	while (Iterator != NULL) {
		CurrentTransformation = StepTransformationIterator(&Iterator);
//		String_t Name = GetTransformationNameStr(CurrentTransformation);

		MaxFormLength = max(MaxFormLength, CurrentTransformation->Name.Length);
		MaxID = max(MaxID, CurrentTransformation->ID);
	}

	Iterator = OpenTransformationIterator();
	MaxID = CalculateDigitsInNumber(MaxID, 10);

	write_verbose(AskTransformation, "MaxFormLen=%zu", MaxFormLength);

	while (Iterator != NULL) {
		CurrentTransformation = StepTransformationIterator(&Iterator);

//		char *FormName = GetTransformationNameStr(CurrentTransformation);
		String_t FormName = GetTransformationNameStr(CurrentTransformation);
//		char *FormBuffer = alloca(MaxFormLength+3);
//		snprintf(FormBuffer, MaxFormLength+3,
//				"[%s]", FormName);
		String_t FormBuffer = Str_Merge(3, "[", &FormName, "]");

		size_t Padding = (FormName.Length - CurrentTransformation->Name.Length) + MaxFormLength+2;

//		char *FormDisp = PadRight(FormBuffer, MaxFormLength+2, ' ');
		String_t FormDisp = Str_PadRight(&FormBuffer, Padding, ' ');
		Str_DeleteString(&FormBuffer);

//		char *IdBuffer = alloca(MaxID+1);
//		snprintf(IdBuffer, MaxID+3, "%lu",
//				CurrentTransformation->ID);
		String_t ID = Str_IntToStrU64(CurrentTransformation->ID, 10);
		String_t PaddedID = Str_PadLeft(&ID, MaxID, ' ');

//		char *C_FormDesc = Str_FromString(&CurrentTransformation->Description);
		String_t DescDisp = Str_Slice(
			&CurrentTransformation->Description,
			0, MAX_FORM_DESC
		);

		char *C_DescDisp = Str_FromString(&DescDisp);
		char *C_FormDisp = Str_FromString(&FormDisp);

		char *IdBuf = Str_FromString(&PaddedID);

		bprintf(Buffer, "To use form %s use %s -- %s%s (%lu cost. %lu%% upkeep)\n",
			C_FormDisp,
//			CurrentTransformation->UTF_Name,
			IdBuf,
//			CurrentTransformation->UTF_Desc,
			C_DescDisp, DescDisp.Length < CurrentTransformation->Description.Length ? "..." : "",
			CurrentTransformation->Cost,
			CurrentTransformation->Upkeep
		);

//		free(FormDisp);
		Str_DeleteString(&FormDisp);
		Str_DeleteString(&PaddedID);
		Str_DeleteString(&ID);
		free(IdBuf);
		free(C_DescDisp);
		free(C_FormDisp);
	}

	SwitchBuffer(Buffer);

	while (1) {
//		char *Response = NULL;
//		Prompt("\nSelect a transformation.", &Response, 0);
		String_t Response = Prompt("\nSelect a transformation.", 0);

		if (Response.Chars == NULL) {
			printf("Failed to read a response. Please try again.\n");
			sleep(1000);
			continue;
		}

		TransformationID_t Choice;

		char *cstr = Str_FromString(&Response);
		Choice = atoll(cstr);

		CurrentTransformation = GetTransformationAtIndex(Choice);
		if (CurrentTransformation == NULL || Choice == 0) {
			printf("Unknown transformation '%s'. Please select a valid transformation\n",
					cstr);
			//free(Response);
			free(cstr);
			Str_DeleteString(&Response);

			sleep(1000);
			continue;
		}
		free(cstr);

		break;
	}

	SwitchBuffer(MainBuffer);

	return CurrentTransformation;
}
