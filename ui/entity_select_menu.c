#include<stdlib.h>
#include"console_manager/console.h"
#include<entity.h>
#include"ui.h"

Entity_t *SelectEntity(Entity_t **Entities, size_t EntityCount) {
	BUFHANDLE MainBuffer = ActiveBuffer;
	BUFHANDLE SelectionMenu = CreateBuffer();

	size_t NamePad = 0;
	size_t FormPad = 0;

	for (size_t i = 0; i < EntityCount; i++) {
		size_t NameLen = strlen(Entities[i]->Name);
		if (NameLen > NamePad) NamePad = NameLen;

//		size_t FormLen = strlen(Entities[i]->EntityTransformation->TransformationName);
		if (Entities[i]->EntityTransformation->Name.Length > FormPad)
			FormPad = Entities[i]->EntityTransformation->Name.Length;
	}

	for (size_t i = 0; i < EntityCount; i++) {
		bprintf(SelectionMenu, "#%zu - ", i+1);
		Entities[i]->DisplayEntity(
				SelectionMenu,
				Entities[i],
				0, 0,
				NamePad, FormPad
		);
	}

	SwitchBuffer(SelectionMenu);

	Entity_t *ChosenEntity = NULL;
	String_t Response = Str_CreateString();

	while (ChosenEntity == NULL) {
		Response = Prompt("\nPlease select a target", 1);

		if (Response.Chars == NULL) {
			break;
		} else {
//			size_t EntityNum = atoll(Response);
			uint64_t EntityNum = Str_ToU64(&Response, NULL);

			if (EntityNum == 0 || EntityNum > EntityCount) {
				char *str = Str_FromString(&Response);
				printf("Invalid target %s. Please select a valid target.\n", str);
				free(str);
				continue;
			}

			ChosenEntity = Entities[EntityNum-1];
		}
	}

	SwitchBuffer(MainBuffer);
	DeleteBuffer(SelectionMenu);

	Str_DeleteString(&Response);
//	if (Response != NULL)
//		free(Response);

	return ChosenEntity;
}
