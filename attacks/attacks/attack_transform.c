#include<stdlib.h>
#include"../attacks.h"
#include"../../debug/flags.h"
#include<ui.h>

// easy-to-use attack parameters
#define ATTACK_MINIMUM_ENERGY		0

#ifndef TRANSFORM_IMMEDIATE
#define ATTACK_FIRST_AVAILABLE_ROUND	5
#else
#define ATTACK_FIRST_AVAILABLE_ROUND	0
#endif

#define ATTACK_NAME			"Transform"
#define ATTACK_IDENTIFIER		"transform"
#define ATTACK_DESCRIPTION		"Allows switching transformations. Uses the form's cost in energy."

// Used to identify this attack. Non-unique values may result in undefined behavior
#define ATTACK_ID			13

extern uint64_t Round;

Transformation_t *AskTransformation(void);

static AttackData_t DoAttack(Attack_t *Self, Entity_t *Target, Entity_t *Attacker);

static void Announcer(AttackData_t *Attack);

const Attack_t TransformAttack = {
	.AttackName=ATTACK_NAME,
	.Identifier=ATTACK_IDENTIFIER,
	.Description=ATTACK_DESCRIPTION,

	.MinimumEnergy=ATTACK_MINIMUM_ENERGY,
	.FirstAvailableRound=ATTACK_FIRST_AVAILABLE_ROUND,

	.Available=DefaultCanAttack,
	.Attack=DoAttack,

	.AppliesToAllies=0,
	.AppliesToEnemies=0,

	.ID=ATTACK_ID
};

static AttackData_t DoAttack(Attack_t *Self, Entity_t *Target, Entity_t *Attacker) {
	AttackData_t Result;
	GenAttackData(
		Attacker, 
		Target, 
		Self, 
		0, 
		Target->HealthPoints, 
		&Result
	);

	Result.Announcer = Announcer;

	if (Self->Available(Self, Attacker) == 0) return Result;
	
	Transformation_t *Transformation = AskTransformation();


//	char *Name = GetTransformationNameStr(Transformation);
	String_t Name = GetTransformationNameStr(Transformation);
	char *cstr = Str_FromString(&Name);
	if (Transformation->Cost > Target->Energy) {
		printf("Insufficient energy to use form [%s]\n", cstr);
		Result = NothingAttack.Attack(Self, Target, Attacker);
	} else {
		printf("Using transformation %s.\n", cstr);

		Target->EntityTransformation = Transformation;
		RemoveEnergy(Target, Transformation->Cost);
	}

	free(cstr);
	return Result;
}

static void Announcer(AttackData_t *d) {
//	char *FormName = GetTransformationNameStr(d->Target->EntityTransformation);
	String_t FormName = GetTransformationNameStr(d->Target->EntityTransformation);
	char *Form = Str_FromString(&FormName);

	printf("%s transformed into %s.\n", d->Target->Name, Form);

	free(Form);
}
