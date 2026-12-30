#pragma once
#include "../common/abi.h"

struct ScriptVariant { // GUESS: tagged script value
    short tag; // +0x00 // GUESS: variant type tag
    char pad02[6];
    int value; // +0x08 // GUESS: integer payload
};

struct CharacterObject { // GUESS: character record
    void* vtable; // +0x00 // GUESS: vtable pointer
    int characterId; // +0x08 // GUESS: character identifier
    char pad0C[344];
    int dynastyId; // +0x164 // GUESS: current dynasty identifier
};

struct DynastyHandle { // GUESS: dynasty reference wrapper
    void* vtable; // +0x00 // GUESS: vtable pointer
};

struct DynastyObject { // GUESS: dynasty record containing member IDs
    void* vtable; // +0x00 // GUESS: vtable pointer
    char pad08[88];
    int* memberIds; // +0x60 // GUESS: array of member character IDs
    char pad68[4];
    int memberCount; // +0x6C // GUESS: number of entries in memberIds
};

struct DefaultDynastyHolder { // GUESS: global holder providing the lowborn dynasty ID
    char pad00[8];
    int dynastyId; // +0x08 // GUESS: default dynasty identifier
};

struct ValidityInterface { // GUESS: virtual interface for object validity checks
    virtual void unknown_0() EU5_ABI;
    virtual bool isValid() EU5_ABI; // GUESS: returns whether the object is valid
};

extern "C" DefaultDynastyHolder* gDefaultDynastyHolder; // GUESS: global pointer to the default dynasty holder

extern "C" CharacterObject* EU5_ABI Character_ResolveById(int* characterId); // GUESS: resolves a character object from its ID
extern "C" DynastyHandle* EU5_ABI Dynasty_ResolveById(int* dynastyId); // GUESS: resolves a dynasty handle from its ID
extern "C" DynastyObject* EU5_ABI FindDynastyById(int* dynastyId); // GUESS: resolves a dynasty object from its ID
extern "C" void EU5_ABI MoveMemory(void* destination, void* source, unsigned long long byteCount); // GUESS: shifts overlapping memory regions
extern "C" void EU5_ABI DetachCharacterFromDynasty(DynastyObject* dynasty, CharacterObject* character); // GUESS: notifies the dynasty that a character was removed
extern "C" void EU5_ABI NotifyCharacterStateChanged(CharacterObject* character, int flags); // GUESS: notifies listeners that the character's dynasty changed

extern "C" void EU5_ABI SetLowbornEffect_Execute(void* context, ScriptVariant** variant); // GUESS: removes a character from its dynasty and assigns the default lowborn dynasty
