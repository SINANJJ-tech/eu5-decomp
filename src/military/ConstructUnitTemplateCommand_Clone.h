#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct CommandBaseFields { // GUESS: 16-byte base command data block
    unsigned long long unknown_00; // +0x00
    unsigned long long unknown_08; // +0x08
};
static_assert(sizeof(CommandBaseFields) == 0x10);
static_assert(__builtin_offsetof(CommandBaseFields, unknown_00) == 0x00);
static_assert(__builtin_offsetof(CommandBaseFields, unknown_08) == 0x08);

struct CommandPayload { // GUESS: 32-byte unit template payload block
    unsigned long long unknown_00; // +0x00
    unsigned long long unknown_08; // +0x08
    unsigned long long unknown_10; // +0x10
    unsigned long long unknown_18; // +0x18
};
static_assert(sizeof(CommandPayload) == 0x20);
static_assert(__builtin_offsetof(CommandPayload, unknown_00) == 0x00);
static_assert(__builtin_offsetof(CommandPayload, unknown_08) == 0x08);
static_assert(__builtin_offsetof(CommandPayload, unknown_10) == 0x10);
static_assert(__builtin_offsetof(CommandPayload, unknown_18) == 0x18);

struct CConstructUnitTemplateCommand {
    const void* primaryVtable; // +0x00 GUESS: primary virtual table pointer
    CommandBaseFields baseFields; // +0x08 GUESS: copied base command fields
    const void* secondaryVtable; // +0x18 GUESS: secondary virtual table pointer
    CommandPayload commandPayload; // +0x20 GUESS: copied command payload
};
static_assert(sizeof(CConstructUnitTemplateCommand) == 0x40);
static_assert(__builtin_offsetof(CConstructUnitTemplateCommand, primaryVtable) == 0x00);
static_assert(__builtin_offsetof(CConstructUnitTemplateCommand, baseFields) == 0x08);
static_assert(__builtin_offsetof(CConstructUnitTemplateCommand, secondaryVtable) == 0x18);
static_assert(__builtin_offsetof(CConstructUnitTemplateCommand, commandPayload) == 0x20);

struct OwnedCommandPtr { // GUESS: smart-pointer return slot for cloned command
    CConstructUnitTemplateCommand* ptr; // +0x00 GUESS: owned command pointer
};
static_assert(sizeof(OwnedCommandPtr) == 0x08);
static_assert(__builtin_offsetof(OwnedCommandPtr, ptr) == 0x00);

struct StdBadAlloc { // GUESS: allocation failure exception object
    const void* vtable; // +0x00 GUESS: exception virtual table pointer
    const char* whatMessage; // +0x08 GUESS: exception message text
    unsigned char doFree; // +0x10 GUESS: non-zero when message buffer is owned
    unsigned char pad11[7];
};
static_assert(sizeof(StdBadAlloc) == 0x18);
static_assert(__builtin_offsetof(StdBadAlloc, vtable) == 0x00);
static_assert(__builtin_offsetof(StdBadAlloc, whatMessage) == 0x08);
static_assert(__builtin_offsetof(StdBadAlloc, doFree) == 0x10);
static_assert(__builtin_offsetof(StdBadAlloc, pad11) == 0x11);

extern "C" EU5_ABI void* AllocateMemory(unsigned long long size); // GUESS: allocates heap memory
extern "C" EU5_ABI void CxxThrowException( // GUESS: throws a C++ exception
    StdBadAlloc* exceptionObject,
    const void* throwInfo);

extern "C" const void* const kBadAllocVtable[]; // GUESS: bad_alloc virtual table
extern "C" const char kBadAllocMessage[]; // GUESS: bad_alloc message string
extern "C" const unsigned char kBadAllocThrowInfo[]; // GUESS: bad_alloc exception metadata
extern "C" const void* const kConstructUnitTemplateCommandPrimaryVtable[]; // GUESS: primary virtual table for cloned command
extern "C" const void* const kConstructUnitTemplateCommandSecondaryVtable[]; // GUESS: secondary virtual table for cloned command

extern "C" EU5_ABI OwnedCommandPtr* ConstructUnitTemplateCommand_Clone( // GUESS: allocates and clones command
    const CConstructUnitTemplateCommand* self,
    OwnedCommandPtr* outClone);
