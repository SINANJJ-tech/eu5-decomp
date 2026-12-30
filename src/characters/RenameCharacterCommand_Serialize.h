#pragma once
#include "../common/abi.h"

struct SerializerContext; // GUESS: serialization stream context

struct CRenameCharacterCommand {
    unsigned char pad0[0x20];
    unsigned int characterId; // +0x20 // GUESS: 32-bit character identifier
    unsigned char pad1[4];
    void* nameData; // +0x28 // GUESS: heap string pointer or start of inline name buffer
    unsigned int nameLength; // +0x30 // GUESS: heap string length in bytes
    unsigned char pad2[3];
    unsigned char nameFlags; // +0x37 // GUESS: small-string flags and inline length
    unsigned char key; // +0x38 // GUESS: flag saved as "key"
};

struct SerializedTextRef { // GUESS: non-owning text reference passed to serializer
    void* data; // +0x00 // GUESS: pointer to string bytes
    unsigned int length; // +0x08 // GUESS: string length in bytes
    unsigned char tag; // +0x0C // GUESS: string tag byte
    unsigned char pad0[3];
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerContext* context); // GUESS: begins a serialized field entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(SerializerContext* context, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerContext* context, unsigned int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI void Writer_WriteString(SerializerContext* context, SerializedTextRef* text, unsigned int reserved); // GUESS: writes a text field value
extern "C" EU5_ABI void Serializer_WriteFlag(SerializerContext* context, unsigned int value); // GUESS: writes a flag

extern "C" EU5_ABI unsigned long long RenameCharacterCommand_Serialize(CRenameCharacterCommand* command, SerializerContext* context); // GUESS: saves the object
