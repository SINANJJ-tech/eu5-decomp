#pragma once
#include "../common/abi.h"

struct CPlaceNavalTransportRequestCommand {
    char pad00[0x20];
    unsigned int countryId; // +0x20 // GUESS: country identifier
    unsigned short originId; // +0x24 // GUESS: origin location identifier
    unsigned short destinationId; // +0x26 // GUESS: destination location identifier
};

extern "C" EU5_ABI unsigned long long Serializer_BeginField(void* stream); // GUESS: starts a serialized field entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* stream, unsigned int value); // GUESS: writes a token or delimiter to the stream
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(void* stream, unsigned int value); // GUESS: writes a 32-bit unsigned integer value
extern "C" EU5_ABI unsigned long long Stream_WriteSubObject(void* stream, void* subObject); // GUESS: serializes an embedded sub-object

extern "C" EU5_ABI unsigned long long PlaceNavalTransportRequestCommand_Serialize(CPlaceNavalTransportRequestCommand* self, void* stream); // GUESS: serializes naval transport request command fields
