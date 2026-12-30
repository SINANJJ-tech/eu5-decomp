#pragma once
#include "../common/abi.h"

struct CommandWriter; // GUESS: serialization target stream

struct SmallString { // GUESS: small-string optimized text buffer
    void* heapData; // +0x00 // GUESS: heap string pointer or inline buffer start
    unsigned int heapLength; // +0x08 // GUESS: heap string byte length
    unsigned char pad0C[3];
    unsigned char flags; // +0x0F // GUESS: small-string flag and inline length
};
static_assert(__builtin_offsetof(SmallString, flags) == 0x0F);
static_assert(sizeof(SmallString) == 16);

struct CCreateNewReligionCommand {
    unsigned char pad00[0x20];
    unsigned int religionId; // +0x20 // GUESS: religion or template identifier
    unsigned char pad24[4];
    SmallString name; // +0x28 // GUESS: new religion name
};
static_assert(__builtin_offsetof(CCreateNewReligionCommand, religionId) == 0x20);
static_assert(__builtin_offsetof(CCreateNewReligionCommand, name) == 0x28);

struct StringSlice { // GUESS: non-owning string view passed to writer
    void* data; // +0x00 // GUESS: pointer to string bytes
    unsigned int length; // +0x08 // GUESS: string byte length
    unsigned char flag; // +0x0C // GUESS: terminator or mode flag
    unsigned char pad0D[3];
};
static_assert(__builtin_offsetof(StringSlice, flag) == 0x0C);
static_assert(sizeof(StringSlice) == 16);

extern "C" void EU5_ABI Serializer_BeginField(CommandWriter* writer); // GUESS: starts a serialized field entry
extern "C" unsigned long long EU5_ABI Serializer_WriteToken(CommandWriter* writer, unsigned int token); // GUESS: writes a serialization token
extern "C" void EU5_ABI Serializer_WriteUInt32(CommandWriter* writer, unsigned int value); // GUESS: writes a 32-bit unsigned integer
extern "C" void EU5_ABI Writer_WriteString(CommandWriter* writer, StringSlice* slice, unsigned long long flags); // GUESS: writes a string slice

extern "C" unsigned long long EU5_ABI CreateNewReligionCommand_Serialize(CCreateNewReligionCommand* self, CommandWriter* writer); // GUESS: serializes create new religion command fields
