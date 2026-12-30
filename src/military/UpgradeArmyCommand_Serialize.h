#pragma once
#include "../common/abi.h"

struct CommandArgs; // GUESS: command serialization target

struct CUpgradeArmyCommand {
    unsigned char padding_00[0x20];
    int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(CommandArgs* args); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(CommandArgs* args, int value); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandArgs* args, int unitId); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void UpgradeArmyCommand_Serialize(CUpgradeArmyCommand* self, CommandArgs* args); // GUESS: saves the object
