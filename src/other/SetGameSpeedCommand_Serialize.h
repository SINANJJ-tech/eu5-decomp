#pragma once
#include "../common/abi.h"

struct CSetGameSpeedCommand {
    char padding00[0x20];
    int speed; // +0x20, GUESS: target game speed
};

extern "C" EU5_ABI void Serializer_BeginField(void* context, void* contextCopy); // GUESS: begins writing a command entry
extern "C" EU5_ABI void Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token or delimiter
extern "C" EU5_ABI void Serializer_WriteCount(void* context, int value); // GUESS: writes an integer value

extern "C" EU5_ABI void SetGameSpeedCommand_Serialize(CSetGameSpeedCommand* self, void* context); // GUESS: serializes the set game speed command
