#pragma once

#include<stdint.h>
#include"color/color.h"

typedef uint64_t TransformationID_t;

typedef struct Transformation Transformation_t;

#include<entity.h>

extern const Transformation_t *DefaultTransformation;

typedef Health_t (*GetTransformedAttack_t)(Transformation_t *Self, Entity_t *From, Health_t BaseDamage);
typedef Energy_t (*Maintain_t)(Transformation_t *Self, Entity_t *Possessor);

struct Transformation {
	const char *UTF_Name;
	const char *UTF_Desc;

	String_t Name;
	String_t Description;
//	const char *FormDescription;
//	Color_t FormColor;
	uint32_t FormColor;

	char *Identifier;

	Energy_t Cost;
	Energy_t Upkeep;

	uint64_t TransformationMultiplier;

	GetTransformedAttack_t GetDamage;
	Maintain_t MaintainTransformation;

	TransformationID_t ID;

	void *LuaData;
	String_t DisplayString;
};

Energy_t MaintainTransformation(Transformation_t *Self, Entity_t *Possessor);
String_t GetTransformationNameStr(Transformation_t *NameStr);

extern Transformation_t BaseTransformation;
extern Transformation_t BossTransformation;
extern Transformation_t SuperTransformation;

