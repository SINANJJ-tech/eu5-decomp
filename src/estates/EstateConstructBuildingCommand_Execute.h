#pragma once
#include "../common/abi.h"

struct Location; // GUESS: map location
struct CommandSecondary; // GUESS: secondary subobject on country

struct CommandSecondaryVTable { // GUESS: virtual table for secondary subobject
    void* reserved00; // +0x00
    unsigned char (EU5_ABI *queryFlag)(CommandSecondary* self); // +0x08 GUESS: queries whether country context is active
};

struct CommandSecondary { // GUESS: secondary subobject on country
    const CommandSecondaryVTable* vtable; // +0x00 GUESS: virtual table pointer
};

struct CommandContext { // GUESS: context holding building construction data
    char padding00[0x1A0]; // +0x00
    void* data; // +0x1A0 GUESS: context data pointer
};

struct Country { // GUESS: resolved country
    char padding00[8]; // +0x00
    CommandSecondary secondary; // +0x08 GUESS: subobject queried for context selection
    char padding10[0x33D0]; // +0x10
    CommandContext context; // +0x33E0 GUESS: country-owned command context
};

struct LocationTable { // GUESS: global game state with the location table
    char padding00[0x150]; // +0x00
    Location** entries; // +0x150 GUESS: array of location pointers
    char padding158[4]; // +0x158
    int count; // +0x15C GUESS: number of locations
};

struct CEstateConstructBuildingCommand {
    char padding00[8]; // +0x00
    void* processParam; // +0x08 GUESS: parameter for context processing
    void* finalParam; // +0x10 GUESS: parameter for final construction call
    int countryRef; // +0x18 GUESS: identifier used to look up country
    unsigned short locationIndex; // +0x1C GUESS: index into the location table
};

static_assert(__builtin_offsetof(CEstateConstructBuildingCommand, processParam) == 0x08, "");
static_assert(__builtin_offsetof(CEstateConstructBuildingCommand, finalParam) == 0x10, "");
static_assert(__builtin_offsetof(CEstateConstructBuildingCommand, countryRef) == 0x18, "");
static_assert(__builtin_offsetof(CEstateConstructBuildingCommand, locationIndex) == 0x1C, "");
static_assert(__builtin_offsetof(LocationTable, entries) == 0x150, "");
static_assert(__builtin_offsetof(LocationTable, count) == 0x15C, "");
static_assert(__builtin_offsetof(Country, secondary) == 0x08, "");
static_assert(__builtin_offsetof(Country, context) == 0x33E0, "");
static_assert(__builtin_offsetof(CommandContext, data) == 0x1A0, "");
static_assert(__builtin_offsetof(CommandSecondaryVTable, queryFlag) == 0x08, "");

extern "C" LocationTable* gGameState; // GUESS: global game state
extern "C" Location* gDefaultLocation; // GUESS: default location
extern "C" CommandContext* gFallbackGovernment; // GUESS: fallback command context pointer

extern "C" EU5_ABI Country* Country_ResolveById(void* param); // GUESS: resolves the country
extern "C" EU5_ABI void* ProcessCommandContext(void* contextData, void* processParam); // GUESS: resolves target from context data
extern "C" EU5_ABI void* TransformCommandResult(void* arg); // GUESS: transforms resolved target before final call
extern "C" EU5_ABI unsigned long long ExecuteBuildingConstruction_EstateConstructBuildingCommand(
    void* target,
    Location* entry,
    void* finalParam,
    void* userData); // GUESS: executes final building construction step

extern "C" EU5_ABI unsigned long long EstateConstructBuildingCommand_Execute(
    CEstateConstructBuildingCommand* self,
    void* userData); // GUESS: resolves location and context, then executes construction
