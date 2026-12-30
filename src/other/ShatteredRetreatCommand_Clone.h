#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct BaseFields { // GUESS: copied base command data
    u64 unknown_00;
    u64 unknown_08;
};

static_assert(sizeof(BaseFields) == 0x10);
static_assert(__builtin_offsetof(BaseFields, unknown_00) == 0x00);
static_assert(__builtin_offsetof(BaseFields, unknown_08) == 0x08);

struct CommandPayload { // GUESS: copied shattered retreat payload
    u64 unknown_00;
    u64 unknown_08;
    u64 unknown_10;
    u64 unknown_18;
};

static_assert(sizeof(CommandPayload) == 0x20);
static_assert(__builtin_offsetof(CommandPayload, unknown_00) == 0x00);
static_assert(__builtin_offsetof(CommandPayload, unknown_08) == 0x08);
static_assert(__builtin_offsetof(CommandPayload, unknown_10) == 0x10);
static_assert(__builtin_offsetof(CommandPayload, unknown_18) == 0x18);

struct CShatteredRetreatCommand {
    const void* primaryVtable; // +0x00 // GUESS: primary virtual table pointer
    BaseFields baseFields; // +0x08 // GUESS: base command fields
    const void* secondaryVtable; // +0x18 // GUESS: secondary virtual table pointer
    CommandPayload payload; // +0x20 // GUESS: command payload data
    u32 unknown_40;
    u8 pad44[4];
};

static_assert(sizeof(CShatteredRetreatCommand) == 0x48);
static_assert(__builtin_offsetof(CShatteredRetreatCommand, primaryVtable) == 0x00);
static_assert(__builtin_offsetof(CShatteredRetreatCommand, baseFields) == 0x08);
static_assert(__builtin_offsetof(CShatteredRetreatCommand, secondaryVtable) == 0x18);
static_assert(__builtin_offsetof(CShatteredRetreatCommand, payload) == 0x20);
static_assert(__builtin_offsetof(CShatteredRetreatCommand, unknown_40) == 0x40);
static_assert(__builtin_offsetof(CShatteredRetreatCommand, pad44) == 0x44);

struct BadAllocException { // GUESS: allocation failure exception object
    const void* vtable; // +0x00 // GUESS: exception virtual table pointer
    const char* what; // +0x08 // GUESS: error message string
    u64 doFreeAndPad; // +0x10 // GUESS: ownership flag and padding
};

static_assert(sizeof(BadAllocException) == 0x18);
static_assert(__builtin_offsetof(BadAllocException, vtable) == 0x00);
static_assert(__builtin_offsetof(BadAllocException, what) == 0x08);
static_assert(__builtin_offsetof(BadAllocException, doFreeAndPad) == 0x10);

extern "C" const void* const kShatteredRetreatPrimaryVtable[]; // GUESS: primary vtable for shattered retreat command
extern "C" const void* const kShatteredRetreatSecondaryVtable[]; // GUESS: secondary vtable for shattered retreat command
extern "C" const void* const kBadAllocVtable[]; // GUESS: vtable for allocation failure exception
extern "C" const char kBadAllocMessage[]; // GUESS: message for allocation failure exception
extern "C" const u8 kBadAllocThrowInfo[]; // GUESS: exception throw descriptor for allocation failure

extern "C" EU5_ABI void* AllocateMemory(u64 size); // GUESS: allocates heap memory
extern "C" EU5_ABI void CxxThrowException(void* exceptionObject, const void* throwInfo); // GUESS: throws runtime exception

extern "C" EU5_ABI CShatteredRetreatCommand** ShatteredRetreatCommand_Clone( // GUESS: allocates and copies a shattered retreat command
    const CShatteredRetreatCommand* self,
    CShatteredRetreatCommand** outClone);
