#pragma once
#include "../common/abi.h"

struct CSetPlayerProficiencyCommand {
    unsigned char pad00[0x20];
    unsigned int countryId; // +0x20 // GUESS: country identifier, -1 when unset
    unsigned int proficiencyIndex; // +0x24 // GUESS: index into the proficiency table
};

struct ProficiencyContext { // GUESS: player or serialization context
    unsigned char pad00[0x1C];
    unsigned char flag; // +0x1C // GUESS: mode or completion flag
};

struct ProficiencyTableEntry { // GUESS: entry in the proficiency lookup table
    void* selectedCommand; // +0x00 // GUESS: pointer to the selected proficiency descriptor
    unsigned char pad08[0x08];
};

struct ProficiencyResult { // GUESS: name of the proficiency and its length
    void* selectedCommand; // +0x00 // GUESS: pointer to the selected proficiency descriptor
    unsigned int length; // +0x08 // GUESS: length of the name
    unsigned char successFlag; // +0x0C // GUESS: status flag cleared before submission
    unsigned char pad0D[0x03];
};

extern "C" void EU5_ABI Serializer_BeginField(ProficiencyContext* context); // GUESS: prepares context for a new entry
extern "C" unsigned long long EU5_ABI Serializer_WriteToken(ProficiencyContext* context, unsigned int token); // GUESS: writes a token
extern "C" void EU5_ABI Serializer_WriteUInt32(ProficiencyContext* context, unsigned int value); // GUESS: writes a 32-bit value
extern "C" void EU5_ABI Writer_WriteString(ProficiencyContext* context, ProficiencyResult* result, unsigned int count); // GUESS: submits the queried proficiency result
extern "C" unsigned int EU5_ABI MeasureString(void* selected); // GUESS: measures the length of the name

extern "C" ProficiencyTableEntry gProficiencyTable[]; // GUESS: lookup table of proficiency entries
extern "C" unsigned char gDefaultText[]; // GUESS: default text

extern "C" unsigned long long EU5_ABI SetPlayerProficiencyCommand_Write(void* command, void* context); // GUESS: saves the object
