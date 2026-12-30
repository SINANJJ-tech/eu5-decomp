#pragma once
#include "../common/abi.h"

struct CAttachUnitCommand
{
    unsigned char padding0[0x20];
    int unitId;   // +0x20 // GUESS: unit identifier to attach
    int targetId; // +0x24 // GUESS: target unit identifier
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a token or key
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, unsigned int value); // GUESS: writes an unsigned 32-bit integer

extern "C" EU5_ABI void AttachUnitCommand_Serialize(CAttachUnitCommand* command, void* writer); // GUESS: serializes attach unit command fields
