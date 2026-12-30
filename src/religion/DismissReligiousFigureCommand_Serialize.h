#pragma once
#include "../common/abi.h"

struct Serializer; // GUESS: opaque serialization context

struct CDismissReligiousFigureCommand {
    void* vtable;               // +0x00 // GUESS: virtual function table pointer
    unsigned char pad08[0x18];  // +0x08
    int countryId;               // +0x20 // GUESS: country identifier, -1 when unset
    int religiousFigureId;               // +0x24 // GUESS: religious figure identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(Serializer* serializer); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(Serializer* serializer, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(Serializer* serializer, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void DismissReligiousFigureCommand_Serialize(CDismissReligiousFigureCommand* command, Serializer* serializer); // GUESS: saves the object
