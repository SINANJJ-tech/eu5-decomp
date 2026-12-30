#pragma once
#include "../common/abi.h"

struct CommandArgs; // GUESS: command serialization target

struct CUpgradeArmyCommand {
    unsigned char padding_00[0x20];
    int linkedId; // +0x20 // GUESS: linked entity identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(CommandArgs* args); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(CommandArgs* args, int value); // GUESS: writes an integer token or value
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandArgs* args, int linkedId); // GUESS: writes the linked identifier

extern "C" EU5_ABI void UpgradeArmyCommand_Serialize(CUpgradeArmyCommand* self, CommandArgs* args); // GUESS: writes command data into args
