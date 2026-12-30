#pragma once
#include "../common/abi.h"

struct CommandWriter; // GUESS: serialization target stream

struct CRenameLocationCommand {
    unsigned char pad00[0x20];
    unsigned short locationId; // +0x20 // GUESS: target location identifier
    unsigned char pad22[0x06];
    void* nameData; // +0x28 // GUESS: heap string pointer or inline string buffer start
    unsigned int nameLength; // +0x30 // GUESS: heap string byte length
    unsigned char pad34[0x03];
    unsigned char nameFlags; // +0x37 // GUESS: small-string flag and inline length
};

struct StringSlice { // GUESS: non-owning string view passed to writer
    void* data; // +0x00 // GUESS: pointer to string bytes
    unsigned int length; // +0x08 // GUESS: string byte length
    unsigned char flag; // +0x0C // GUESS: terminator or mode flag
    unsigned char pad0D[3];
};

extern "C" void EU5_ABI Serializer_BeginField(CommandWriter* writer); // GUESS: starts a serialized field entry
extern "C" unsigned long long EU5_ABI Serializer_WriteToken(CommandWriter* writer, unsigned int token); // GUESS: writes a serialization token
extern "C" void EU5_ABI Serializer_WriteUInt32(CommandWriter* writer, unsigned short value); // GUESS: writes a 16-bit unsigned integer
extern "C" void EU5_ABI Writer_WriteString(CommandWriter* writer, StringSlice* text, unsigned int flags); // GUESS: writes a string slice

extern "C" unsigned long long EU5_ABI RenameLocationCommand_Serialize(CRenameLocationCommand* self, CommandWriter* writer); // GUESS: serializes rename location command fields
