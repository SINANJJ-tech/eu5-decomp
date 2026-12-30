#pragma once
#include "../common/abi.h"

struct BuildingTypeVTable; // GUESS: virtual method table for a building type

struct BuildingType // GUESS: polymorphic building type descriptor
{
    BuildingTypeVTable* vptr; // +0x00 // GUESS: pointer to virtual method table
};

struct BuildingTypeVTable // GUESS: virtual method table for a building type
{
    bool (EU5_ABI *unknown_slot0)(BuildingType*);
    bool (EU5_ABI *isCancelable)(BuildingType*); // +0x08 // GUESS: returns whether construction can be canceled
};

struct Country; // GUESS: country object resolved from country ID
struct CommandContext; // GUESS: execution context passed to the cancel helper

struct CCancelConstructionCommand
{
    void* vptr;                // +0x00 // GUESS: pointer to virtual method table
    unsigned char pad08[0x18];
    unsigned int countryId;   // +0x20 // GUESS: target country identifier
    unsigned int buildingId;   // +0x24 // GUESS: building type identifier
};

extern "C" BuildingType* EU5_ABI LookupBuildingType(unsigned int* buildingId); // GUESS: resolves a building type from its ID
extern "C" Country* EU5_ABI Country_ResolveById(unsigned int* countryId); // GUESS: resolves a country from its ID
extern "C" unsigned int EU5_ABI CancelConstruction(Country* country, BuildingType* buildingType, CommandContext* context); // GUESS: cancels building construction in a country

extern "C" unsigned int EU5_ABI CancelConstructionCommand_Execute(CCancelConstructionCommand* self, CommandContext* context); // GUESS: cancels construction if the building type permits it
