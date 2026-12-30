#pragma once
#include "../common/abi.h"

struct Noble; // GUESS: noble character entity
struct NobleOwner; // GUESS: owner associated with a noble

struct NobleHandle { // GUESS: 32-bit handle referencing a noble
    unsigned int value; // +0x00 GUESS: handle identifier
};

struct CMarryNobleCommand {
    unsigned char pad00[0x08];
    NobleHandle firstNobleHandle; // +0x08 GUESS: handle to the first noble
    NobleHandle secondNobleHandle; // +0x0C GUESS: handle to the second noble
};

struct NobleVtable { // GUESS: virtual method table for Noble
    unsigned char pad00[0x08];
    bool (EU5_ABI *isValid)(Noble* noble); // +0x08 GUESS: checks whether the noble is valid
};

struct OwnerRef { // GUESS: reference to a noble's owner
    unsigned char unknown00[0x04];
};

struct Noble { // GUESS: noble character entity
    const NobleVtable* vtable; // +0x00 GUESS: pointer to noble vtable
    unsigned char pad08[0x120];
    OwnerRef ownerRef; // +0x128 GUESS: reference to the noble's owner
};

static_assert(sizeof(NobleHandle) == 0x04);
static_assert(__builtin_offsetof(CMarryNobleCommand, firstNobleHandle) == 0x08);
static_assert(__builtin_offsetof(CMarryNobleCommand, secondNobleHandle) == 0x0C);
static_assert(__builtin_offsetof(NobleVtable, isValid) == 0x08);
static_assert(__builtin_offsetof(Noble, vtable) == 0x00);
static_assert(__builtin_offsetof(Noble, ownerRef) == 0x128);

extern "C" EU5_ABI Noble* Character_ResolveById2(NobleHandle* handle); // GUESS: resolves a noble handle to a Noble
extern "C" EU5_ABI NobleOwner* Country_ResolveById(OwnerRef* ownerRef); // GUESS: resolves an owner reference to a NobleOwner
extern "C" EU5_ABI bool ExecuteMarryNoble(
    NobleOwner* owner,
    Noble* firstNoble,
    Noble* secondNoble,
    void* context); // GUESS: performs the marriage between two nobles

extern "C" EU5_ABI bool MarryNobleCommand_Execute(CMarryNobleCommand* command, void* context); // GUESS: resolves both nobles and executes the marriage command
