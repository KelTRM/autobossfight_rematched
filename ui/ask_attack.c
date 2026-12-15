#include<stdio.h>
#include<stdlib.h>
#include<entity.h>
//#include"../entity/entity.h"
#include"../utils/sleep.h"
#include"../attacks/attack_manager.h"
#include"color/color.h"
#include"console_manager/console.h"
#include"strings.h"
#include"ui.h"
#include"../debug/debug.h"
#include"debug_processor/debug_processor.h"

#define ATTACK_DISPLAY_FORMAT		"To use a %s use %s"

void PrintAttack(Attack_t *Attack, size_t NamePadding, size_t MaxID);

int AskAttack(Entity_t *CurrentPlayer, uint64_t Round) {
	ClearScreen();
	RefreshScoreboard(0);

	Attack_t *CurrentAttack;
	AttackIter_t Iterator = OpenAttackIterator();

	printf("\n");

	size_t MaxAttackLength = 0;
	size_t MaxIDLength = 0;

	while (Iterator != NULL) {
		CurrentAttack = StepAttackIterator(&Iterator);
		size_t CurrentAttackLength = strlen(CurrentAttack->AttackName);
		if (CurrentAttackLength > MaxAttackLength)
			MaxAttackLength = CurrentAttackLength;

		if (CurrentAttack->ID > MaxIDLength)
			MaxIDLength = CurrentAttack->ID;
	}

	Iterator = OpenAttackIterator();

	while (Iterator != NULL) {
		CurrentAttack = StepAttackIterator(&Iterator);
		PrintAttack(CurrentAttack, MaxAttackLength, MaxIDLength);
	}
//	size_t AttackIndex = 0;

//	printf("\n");

//	while ((CurrentAttack = GetAttackAtIndex(++AttackIndex)) != NULL) {
//		PrintAttack(CurrentAttack, AttackIndex);
//	}

	printf("\nCurrent round: %ld\n\nIt's currently %s's turn.\n", Round, CurrentPlayer->Name);
	write_log(Info, "Currently playing - %s", CurrentPlayer->Name);

	if (GetEnemyAtIndex(CurrentPlayer, 0) == NULL) {
		// easter egg
		printf("%s is a pacifist.\n", CurrentPlayer->Name);
		return 0;
	}

	AttackID_t ChosenAttack = (AttackID_t)-1;	
	Entity_t *Target = NULL;

	Attack_t *Attack = NULL;

	while (ChosenAttack == (AttackID_t)-1) {
		BUFHANDLE b = CreateBuffer();
		CopyBuffer(INVALID_BUFFER_HANDLE, b);

		String_t Result = Prompt("Which attack are you gonna use?", 0);

		CopyBuffer(b, INVALID_BUFFER_HANDLE);
		RefreshScreen();

		DeleteBuffer(b);

		int IsCmd = ProcessDebugCmd(&Result);	// come back to this
		char *cstr = Str_FromString(&Result);
		if (IsCmd != 0) {
			write_log(Info, "Recieved command '%s'", cstr+1);
			sleep(1000);
			continue;
		}

		if (Result.Chars == NULL) {
			printf("[ERROR] Failed to prompt.\n");
			break;
		}

		AttackID_t AttackID = atoi(cstr);
		Attack = GetAttackAtIndex(AttackID);

		if (Attack == NULL || AttackID == 0) {
			printf("Invalid Attack '%s'. Please choose a valid attack.\n", cstr);
			free(cstr);
			sleep(1000);
		
//			free(Result);
			continue;
		}
		free(cstr);
//		free(Result);

		if (Attack->Available(Attack, CurrentPlayer) == 0) {
			printf("Attack %s is not yet available.\n", Attack->AttackName);

			write_log(Info, "Player %s failed to perform attack %s.", CurrentPlayer->Name, Attack->AttackName);

			sleep(1000);
			continue;
		}

		write_verbose(Info, "Player %s has selected attack %s.",
				CurrentPlayer->Name, Attack->AttackName);

		printf("You have chosen attack '%s'.\n", Attack->AttackName);
		while (1) {
			b = CreateBuffer();
			CopyBuffer(INVALID_BUFFER_HANDLE, b);

			//char *Result;
			write_verbose(Info, "Confirming attack...", "");
			String_t Result = Prompt("Are you sure you want to use this attack?", 0);

			CopyBuffer(b, INVALID_BUFFER_HANDLE);
			RefreshScreen();

			DeleteBuffer(b);

			Codepoint_t First = Result.Chars[0];
			Str_DeleteString(&Result);

			if (First == 'y') {
				write_log(Info, "Player has confirmed attack %s", Attack->AttackName);

				ChosenAttack = AttackID-1;
				break;
			} else if (First == 'n') {
				write_verbose(Info, "Player has rejected attack %s", Attack->AttackName);
				break;
			};
			// pretty sure there used to be a memory leak here?
		}

		flush_debug();
	}

	if (Attack == NULL) {
		printf("Current attack is unknown.");
	}

	size_t AttackeeCount;
	Entity_t **Attackees = GetApplicableEntities(
		Attack,
		CurrentPlayer,
		&AttackeeCount
	);

	Target = NULL;

	if (AttackeeCount > 1) {
		Target = SelectEntity(Attackees, AttackeeCount);
		if (Target == NULL) {
			printf("Failed to read target for '%s'. Defaulting to self\n",
					Attack->AttackName);
			Target = CurrentPlayer;
		}
	} else {
		Target = Attackees[0];
	}

	free(Attackees);

	AttackEntity(Attack, Target, CurrentPlayer);
	return 0;
}

void PrintAttack(Attack_t *Attack, size_t NamePadding, size_t MaxID) {
	size_t NameLength = strlen(Attack->AttackName);
	char *PaddedName = PadRight(Attack->AttackName, NamePadding+1, ' ');
	PaddedName[NameLength] = ',';

	size_t MaxDigits = CalculateDigitsInNumber(MaxID, 10);

	char *IdStr = IntToStr(Attack->ID);
	char *ID = PadLeft(IdStr, MaxDigits, ' ');
	free(IdStr);

	if (Attack->FirstAvailableRound > 0) {
		GetTerminalForegroundColorStr(100, 100, 100);
		printf(ATTACK_DISPLAY_FORMAT " (Available round %ld+)",
				PaddedName, ID,
				Attack->FirstAvailableRound);
		ResetTerminalForegroundColorStr();
	} else {
		printf(ATTACK_DISPLAY_FORMAT,
				PaddedName, ID);

		if (Attack->MinimumEnergy > 0)
			printf(" (Requires at least %ld%% energy)", Attack->MinimumEnergy);
	}

	free(ID);
	free(PaddedName);
	printf("\n");
}
