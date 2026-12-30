#pragma once
#include "../common/abi.h"

struct BuildingTargetVtable; // GUESS: virtual function table for building target

struct BuildingTarget { // GUESS: target building object
    const BuildingTargetVtable* vtable; // +0x00 GUESS: virtual function table pointer
};

struct BuildingTargetVtable { // GUESS: virtual function table for building target
    void* unknown_00; // +0x00
    bool (EU5_ABI* isValid)(BuildingTarget* self); // +0x08 GUESS: checks whether target is valid
};

struct CDestroyBuildingCommand {
    char pad0[0x20]; // +0x00
    int targetHandle; // +0x20 GUESS: handle for building target
    int countryId; // +0x24 GUESS: country identifier
};

extern "C" EU5_ABI BuildingTarget* ResolveBuildingTarget(const void* targetRef); // GUESS: resolves building target from handle
extern "C" EU5_ABI void* Country_ResolveById(const void* countryRef); // GUESS: resolves the country from its identifier
extern "C" EU5_ABI unsigned int ExecuteDestroyBuilding(void* country, BuildingTarget* target, void* userData); // GUESS: executes building destruction

extern "C" EU5_ABI unsigned int DestroyBuildingCommand_Execute(CDestroyBuildingCommand* self, void* userData); // GUESS: validates target and executes destroy building command
