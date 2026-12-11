#define USE_STD_STRLEN

#include<lua.h>
#include<stdlib.h>
#include<stddef.h>
#include<string.h>
#include"../../transformations/transformation_manager.h"
#include"../../transformations/default_transformation.h"
#include"../../registration/registration_allocator.h"
#include"../lua_bossfight.h"
#include"strings.h"
#include"types/plugin/lua_plugin.h"
#include"types/lua_types.h"
#include"../../utils/offset.h"

//	PluginField(L, "name",		LUA_TSTRING, lua_pushnil(L), 0, "name");
//	PluginField(L, "cost",		LUA_TNUMBER, lua_pushnil(L), 0, "cost");
//	PluginField(L, "upkeep",	LUA_TNUMBER, lua_pushnil(L), 0, "upkeep");
//	PluginField(L, "multiplier",	LUA_TNUMBER, lua_pushnil(L), 0, "multiplier");
//	PluginField(L, "on_damage",	LUA_TFUNCTION, lua_pushnil(L), 1, "on_damage");
//	PluginField(L, "on_upkeep",	LUA_TFUNCTION, lua_pushnil(L), 1, "on_upkeep");

#define GetFieldWithType(L, idx, name, type)	do {	\
	int tp = lua_getfield((L), (idx), (name));	\
	if ((type) != tp) {				\
		TypeError((L), (type), tp);		\
	}						\
} while (0);

int GetRegistryTable(lua_State *L, const char *Location);
Transformation_t ConvertTableToTransformation(lua_State *L, PluginID_t ID, const char *Name);

size_t CopyTransformation(Transformation_t *From, Transformation_t *To);

size_t RegisterLuaTransformations(void *LuaState, RegistrationMgr_t *Manager) {
	struct BossfightLuaState *Lua = LuaState;
	lua_State *L = Lua->L;

	GetRegistryTable(L, "bossfight.plugins.transformation");
	size_t PluginCount = lua_rawlen(L, -1);
	write_verbose(RegisterLuaTransformations, "found %d transformations", PluginCount);

	size_t Registrations = 0;

	for (size_t i = 1; i <= PluginCount; i++) {
		int top = lua_gettop(L);
		int type = lua_rawgeti(L, -1, i);
		write_verbose(RegisterLuaTransformations, "type %s @ idx %d & top=%d",
				lua_typename(L, type), i, top);
		if (type != LUA_TTABLE) {
			lua_pop(L, 1);
			continue;
		}

		int EntryCount = 0;
		int MaxID = 0;
		lua_pushnil(L);
	
		type = lua_type(L, -2);

		while (lua_next(L, -2) != 0) {
			type = lua_type(L, -1);
			EntryCount++;

			type = lua_getfield(L, -1, "id");
			if (type == LUA_TNUMBER) {
				lua_Integer id = lua_tointeger(L, -1);
				if (MaxID < id) MaxID = id;
			}

			lua_pop(L, 2);
		}

		MaxID = max(EntryCount, MaxID);

		PluginID_t Plugin;
		size_t Blocks = AllocatePlugin(Manager, MaxID, &Plugin);
		if (Blocks == 0) {
			// well fuck
			lua_pop(L, 1);
			break;
		}

		lua_pushnil(L);
		while (lua_next(L, -2) != 0) {
			Transformation_t tbl = ConvertTableToTransformation(
				L, i,
				lua_tostring(L, -2)
			);

			Transformation_t *t = malloc(sizeof(Transformation_t));
			CopyTransformation(&tbl, t);

			size_t Count = AddRegistrationToPlugin(
				Manager,
				Plugin, t,
				Offset(Transformation_t, ID),
				sizeof(tbl)
			);

			free(tbl.LuaData);
			if (Count == 0) {
				free(t->LuaData);
//				free(t->TransformationName);
				Str_DeleteString(&tbl.Name);
				free(t->Identifier);
			}

			Registrations += Count;
			lua_pop(L, 1);
		}

		lua_pop(L, 1);
	}

	return Registrations;
}

int GetPluginEntry(const char *RegistrarName, const struct LuaPluginLocation *Location);

//typedef Health_t (*GetTransformedAttack_t)(Transformation_t *Self, Entity_t *From, Health_t BaseDamage);
//typedef Energy_t (*Maintain_t)(Transformation_t *Self, Entity_t *Possessor);

Health_t LuaGetDamage(Transformation_t *Self, Entity_t *From, Health_t BaseDamage);
Energy_t LuaMaintain(Transformation_t *Self, Entity_t *Possessor);

Transformation_t ConvertTableToTransformation(lua_State *L, PluginID_t ID, const char *Name) {
	struct LuaPluginLocation Location = {
		.L=L,
		.PluginID=ID,
		.PluginKey=Name
	};

	Transformation_t Form = { 0 };

	int Result = GetPluginEntry("transformation", &Location);
	if (Result == 0)
		return Form;

	GetFieldWithType(L, -1, "name", LUA_TSTRING);
//	Form.TransformationName = (char*)lua_tostring(L, -1);
	Form.UTF_Name = lua_tostring(L, -1);
	Form.Name = Str_ToString(Form.UTF_Name);
	lua_pop(L, 1);
	
	GetFieldWithType(L, -1, "description", LUA_TSTRING);
	Form.UTF_Desc = lua_tostring(L, -1);
	Form.Description = Str_ToString(Form.UTF_Desc);
	lua_pop(L, 1);

	GetFieldWithType(L, -1, "color", LUA_TNUMBER);
	Form.FormColor = lua_tointeger(L, -1);
	lua_pop(L, 1);

	GetFieldWithType(L, -1, "int_name", LUA_TSTRING);
	Form.Identifier = (char*)lua_tostring(L, -1);
	lua_pop(L, 1);

	GetFieldWithType(L, -1, "cost", LUA_TNUMBER);
	Form.Cost = lua_tonumber(L, -1);
	lua_pop(L, 1);

	GetFieldWithType(L, -1, "upkeep", LUA_TNUMBER);
	Form.Upkeep = lua_tonumber(L, -1);
	lua_pop(L, 1);

	GetFieldWithType(L, -1, "multiplier", LUA_TNUMBER);
	Form.TransformationMultiplier = (double)(lua_tonumber(L, -1) * ATTACK_MULTIPLIER_BASE);
	lua_pop(L, 1);

	int type = lua_getfield(L, -1, "on_damage");

	Form.GetDamage = DefaultGetDamage;
	if (type == LUA_TFUNCTION)
		Form.GetDamage = LuaGetDamage;
	lua_pop(L, 1);

	type = lua_getfield(L, -1, "on_upkeep");

	Form.MaintainTransformation = DefaultMaintainTransformation;
	if (type == LUA_TFUNCTION)
		Form.MaintainTransformation = LuaMaintain;
	lua_pop(L, 2);

	write_verbose(Debug, "got entry of { %s,%s,%d,%d,%d }",
		Form.Identifier, Form.UTF_Name,
		Form.Cost, Form.Upkeep, Form.TransformationMultiplier);

	Form.LuaData = malloc(sizeof(struct LuaPluginLocation));

	if (Form.LuaData != NULL)
		memcpy(Form.LuaData, &Location, sizeof(Location));
	else
		write_log(Error, "Failed to allocate memory for transformation %s. "
				"This form may not work as intended.", Form.Identifier);

//	Form.LuaData = &Location;

	return Form;
}

// Creates a hard copy of a transformation
size_t CopyTransformation(Transformation_t *From, Transformation_t *To) {
	if (To == NULL || From == NULL)
		return 0;
	memcpy(To, From, sizeof(Transformation_t));
	
	if (From->UTF_Name != NULL) {
		To->UTF_Name = malloc(strlen(From->UTF_Name)+1);
		if (To->UTF_Name != NULL)
			strcpy((char*)To->UTF_Name, From->UTF_Name);
	}

	if (From->UTF_Desc != NULL) {
		To->UTF_Desc = malloc(strlen(From->UTF_Desc)+1);
		if (To->UTF_Desc != NULL)
			strcpy((char*)To->UTF_Desc, From->UTF_Desc);
	}

	To->Name = Str_Copy(&From->Name);
	To->Description = Str_Copy(&From->Description);
//	To->Name = Str_ToString(To->UTF_Name);
//	To->Description = Str_ToString(To->UTF_Desc);

	if (To->Identifier != NULL) {
		To->Identifier = malloc(strlen(From->Identifier)+1);
		if (To->Identifier != NULL)
			strcpy(To->Identifier, From->Identifier);
	}

	if (To->LuaData != NULL) {
		To->LuaData = malloc(sizeof(struct LuaPluginLocation));
		if (To->LuaData != NULL)
			memcpy(
				To->LuaData,
				From->LuaData,
				sizeof(struct LuaPluginLocation)
			);
	}

	return sizeof(Transformation_t);
}

//typedef Health_t (*GetTransformedAttack_t)(Transformation_t *Self, Entity_t *From, Health_t BaseDamage);
Health_t LuaGetDamage(Transformation_t *Self, Entity_t *From, Health_t BaseDamage) {
	if (Self->LuaData == NULL) return BaseDamage;

	struct LuaPluginLocation *Form = Self->LuaData;
	lua_State *L = Form->L;

	GetPluginEntry("transformation", Form);
	CreateEntityTable(L, From);	// from
	lua_getfield(L, -2, "on_damage");

	lua_pushvalue(L, -3);		// self
	lua_pushvalue(L, -3);		// from
	lua_pushinteger(L, BaseDamage);	// base
	
	lua_call(L, 3, 1);

	int type = lua_type(L, -1);
	TypeAssert("function on_damage()", LUA_TNUMBER, type);

	lua_pushvalue(L, -2);

	Entity_t FromTable = GetEntityFromTable(L);
	From->Energy = FromTable.Energy;
	From->Attack = FromTable.Attack;
	From->HealthPoints = FromTable.HealthPoints;

	lua_pop(L, 1);

	lua_Number Result = lua_tonumber(L, -1);
	lua_pop(L, 2);

	return (Health_t)Result;
}

//typedef Energy_t (*Maintain_t)(Transformation_t *Self, Entity_t *Possessor);
Energy_t LuaMaintain(Transformation_t *Self, Entity_t *Possessor) {
	if (Self->LuaData == NULL) return Self->Upkeep;

	struct LuaPluginLocation *Form = Self->LuaData;
	lua_State *L = Form->L;

	GetPluginEntry("transformation", Form);
	CreateEntityTable(L, Possessor);
	lua_getfield(L, -2, "on_upkeep");

	lua_pushvalue(L, -3);	// self
	lua_pushvalue(L, -3);	// user
	lua_call(L, 2, 1);	// on_upkeep(self, user)
	
	TypeAssert("function on_upkeep()",
		LUA_TNUMBER, lua_type(L, -1));

	lua_pushvalue(L, -2);

	Entity_t FromTable = GetEntityFromTable(L);
	Possessor->Energy = FromTable.Energy;
	Possessor->Attack = FromTable.Attack;
	Possessor->HealthPoints = FromTable.HealthPoints;

	lua_pop(L, 1);

	Energy_t Result = lua_tonumber(L, -1);
	lua_pop(L, 2);

	return Result;
}
