#pragma once
#include "../common/abi.h"

struct CharacterHandle { // GUESS: 32-bit character handle
    unsigned int id; // +0x00 GUESS: character handle identifier
};

struct OwnerRef { // GUESS: reference to character's owner
    unsigned char unknown_00[1]; // +0x00
};

struct OwnerObject; // GUESS: resolved owner object
struct Character; // GUESS: character object

struct CharacterVTable { // GUESS: virtual table for character
    void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(Character* self); // +0x08 GUESS: checks whether character is valid
};

struct Character { // GUESS: character object
    const CharacterVTable* vtable; // +0x00 GUESS: virtual table pointer
    unsigned char pad_08[0x120]; // +0x08
    OwnerRef ownerRef; // +0x128 GUESS: reference to owning object
};

struct CMarryNobleCommand {
    unsigned char pad_00[0x20]; // +0x00
    CharacterHandle firstNobleHandle; // +0x20 GUESS: handle to first character
    CharacterHandle secondNobleHandle; // +0x24 GUESS: handle to second character
};

static_assert(sizeof(void*) == 8);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(CharacterHandle) == 4);
static_assert(__builtin_offsetof(CharacterVTable, isValid) == 0x08);
static_assert(__builtin_offsetof(Character, vtable) == 0x00);
static_assert(__builtin_offsetof(Character, ownerRef) == 0x128);
static_assert(__builtin_offsetof(CMarryNobleCommand, firstNobleHandle) == 0x20);
static_assert(__builtin_offsetof(CMarryNobleCommand, secondNobleHandle) == 0x24);

extern "C" EU5_ABI Character* Character_ResolveById2(
    CharacterHandle* handle); // GUESS: resolves character pointer from handle
extern "C" EU5_ABI OwnerObject* Country_ResolveById(
    OwnerRef* ownerRef); // GUESS: resolves owner object from character reference
extern "C" EU5_ABI unsigned long long ExecuteMarryNoble(
    OwnerObject* owner,
    Character* firstNoble,
    Character* secondNoble,
    void* context); // GUESS: performs marriage action with resolved objects

extern "C" EU5_ABI unsigned long long MarryNobleCommand_Execute_2(
    CMarryNobleCommand* command, void* context); // GUESS: validates characters and executes marriage
