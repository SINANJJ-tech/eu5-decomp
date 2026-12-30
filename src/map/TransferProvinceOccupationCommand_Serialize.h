#pragma once
#include "../common/abi.h"

struct SerializerContext; // GUESS: opaque serialization context

struct CTransferProvinceOccupationCommand {
    unsigned char pad00[0x20];  // +0x00
    int sourceCountryId;        // +0x20 // GUESS: source country identifier
    int targetCountryId;        // +0x24 // GUESS: target country identifier
    int provinceId;             // +0x28 // GUESS: province identifier
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerContext* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerContext* context, int token); // GUESS: writes a serialization token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerContext* context, int value); // GUESS: writes a 32-bit signed integer

extern "C" EU5_ABI void TransferProvinceOccupationCommand_Serialize(CTransferProvinceOccupationCommand* command, SerializerContext* context); // GUESS: serializes the transfer province occupation command
