#pragma once
#include "../common/abi.h"

struct CDisbandAllLeviesCommand {
    char pad00[0x20];
    unsigned int countryId; // +0x20 // GUESS: country identifier, -1 when unset
    unsigned int typeIndex; // +0x24 // GUESS: index of the levy type, 0 when unset
};

struct CommandContext { // GUESS: command serialization context
    char pad00[0x1C];
    unsigned char skipExtraFinalCall; // +0x1C // GUESS: suppresses an extra closing token when non-zero
};

struct LevyTableEntry { // GUESS: entry in the levy command lookup table
    void* selectedCommand; // +0x00 // GUESS: pointer to levy command descriptor
    char pad08[8];
};

struct DisbandParams { // GUESS: descriptor passed when serializing the levy type
    void* selectedCommand; // +0x00 // GUESS: pointer to selected levy command descriptor
    unsigned int descriptorLength; // +0x08 // GUESS: length or metric computed from selectedCommand
    unsigned char flag; // +0x0C // GUESS: zeroed flag byte
    char pad0D[3];
};

extern "C" LevyTableEntry gLevyCommandTable[]; // GUESS: table of levy command descriptors indexed by levyIndex
extern "C" unsigned char gDefaultLevyCommand; // GUESS: fallback levy command descriptor for out-of-range indices

extern "C" void EU5_ABI Serializer_BeginField(CommandContext* context); // GUESS: begins a command serialization section
extern "C" unsigned long long EU5_ABI Serializer_WriteToken(CommandContext* context, unsigned int token); // GUESS: writes a token
extern "C" void EU5_ABI Serializer_WriteUInt32(CommandContext* context, unsigned int countryId); // GUESS: writes a 32-bit value
extern "C" unsigned int EU5_ABI MeasureString(void* commandDescriptor); // GUESS: computes length or value for the selected command descriptor
extern "C" void EU5_ABI Writer_WriteString(CommandContext* context, volatile DisbandParams* params, unsigned int count); // GUESS: writes the disband parameter descriptor to the context

extern "C" unsigned long long EU5_ABI DisbandAllLeviesCommand_Serialize(CDisbandAllLeviesCommand* self, CommandContext* context); // GUESS: saves the object
