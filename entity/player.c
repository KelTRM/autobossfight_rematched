#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<alloca.h>
#include"entity.h"
#include"transformation.h"
#include"../ui/ui.h"
//#include"../ui/strings.h"
#include"../string/strings.h"
#include"../ui/color/color.h"

//char *GetEntityNameFormDisp(Entity_t *Entity, size_t NamePadding, size_t FormPadding);
String_t GetEntityNameFormDisp(Entity_t *Entity, size_t NamePadding, size_t FormPadding);

const Health_t PlayerAttack = 20000;
const Energy_t StartingEnergy = 100;

extern Entity_t *Entities;
extern size_t EntityCount;

static int PlayerDisplay(BUFHANDLE Where,
			Entity_t *Self,
			int ShowEnergy,
			size_t HealthPadding,
			size_t NamePadding,
			size_t FormPadding) {
	size_t PrintedChars = 0;

//	char *HpStr = IntToStr(Self->HealthPoints);
//	char *HealthStr = PadLeft(HpStr, HealthPadding, ' ');
//	free(HpStr);
	String_t HpStr = Str_IntToStrU64(Self->HealthPoints, 10);
	String_t HealthStr = Str_PadLeft(&HpStr, HealthPadding, ' ');
	Str_DeleteString(&HpStr);

	// not gonna worry about stringifying it
//	char *DispStr = GetEntityNameFormDisp(Self, NamePadding, FormPadding);
	String_t DispStr = GetEntityNameFormDisp(Self, NamePadding, FormPadding);

	// nor this
	char *progressbar = ProgressBar(
		Self->Energy,
		ENERGY_DISP_PRECISION,
		(Color_t){
			.r=0,
			.g=100,
			.b=255
		}
	);

	char *CHP = Str_FromString(&HealthStr);
	char *CDisp = Str_FromString(&DispStr);

	PrintedChars += bprintf(Where, "%s has %s hp",
				CDisp, CHP);

	if (CHP != NULL) free(CHP);
	if (CDisp != NULL) free(CDisp);

	if (ShowEnergy)
		PrintedChars += bprintf(Where, " %s (%ld%%)", progressbar, Self->Energy);

	PrintedChars += bprintf(Where, "\n");

	free(progressbar);
//	free(DispStr);
//	free(HealthStr);
	Str_DeleteString(&HealthStr);
	Str_DeleteString(&DispStr);

	return PrintedChars;
}

Entity_t CreatePlayer(const char *Name, Health_t MaxHP, Health_t MinHeal, Health_t MaxHeal, Color_t PlayerColor, int IsBot) {
	Entity_t e = { 0 };

	e.Attack = PlayerAttack;
	e.Energy = StartingEnergy;

	e.HealthPoints = MaxHP;
	e.HealingMinimum = MinHeal;
	e.HealingMaximum = MaxHeal;

	e.Name = Name;
	e.Enemies = NULL;

	if (IsBot) e.TakeTurn = AITurn;
	else e.TakeTurn = AskAttack;
	
	e.DisplayEntity = PlayerDisplay;

	e.AI_RechargeEnergy = 0;

	e.Type = ENTITY_TYPE_PLAYER;
	e.EntityColor = PlayerColor;

	e.AttackMultiplier = ATTACK_MULTIPLIER_BASE;

	e.EntityTransformation = (Transformation_t*)&BaseTransformation;

	return e;
}
