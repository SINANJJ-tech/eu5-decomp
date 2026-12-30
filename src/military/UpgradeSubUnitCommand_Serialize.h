#pragma once
#include "../common/abi.h"

struct CUpgradeSubUnitCommand {
    char padding00[0x20];
    int subUnitId; // +0x20, GUESS: subunit identifier, -1 when unset
};

struct WriteContext; // GUESS: command serialization context

extern "C" EU5_ABI void Serializer_BeginField(WriteContext* context); // GUESS: begins writing a command entry
extern "C" EU5_ABI void Serializer_WriteToken(WriteContext* context, int token); // GUESS: writes a token or delimiter
extern "C" EU5_ABI void Serializer_WriteUInt32(WriteContext* context, int value); // GUESS: writes an identifier value

extern "C" EU5_ABI void UpgradeSubUnitCommand_Serialize(CUpgradeSubUnitCommand* self, WriteContext* context); // GUESS: serializes the upgrade subunit command
