#pragma once
#include "../common/abi.h"

struct Serializer; // GUESS: opaque serialization context

struct CDismissReligiousFigureCommand {
    void* vtable;               // +0x00 // GUESS: virtual function table pointer
    unsigned char pad08[0x18];  // +0x08
    int figureId;               // +0x20 // GUESS: religious figure identifier
    int targetId;               // +0x24 // GUESS: target identifier
};

extern "C" EU5_ABI void Serializer_BeginField(Serializer* serializer); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(Serializer* serializer, unsigned int token); // GUESS: writes a serialization token
extern "C" EU5_ABI void Serializer_WriteUInt32(Serializer* serializer, int value); // GUESS: writes a 32-bit signed integer

extern "C" EU5_ABI void DismissReligiousFigureCommand_Serialize(CDismissReligiousFigureCommand* command, Serializer* serializer); // GUESS: serializes the dismiss religious figure command
