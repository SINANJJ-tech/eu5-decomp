#pragma once
#include "../common/abi.h"

struct TaggedReference { // GUESS: small-buffer or heap-backed reference
    unsigned char pad_0x00[0x18];
    void* heapPtr; // +0x18 // GUESS: inline storage start or heap buffer pointer
    unsigned int length; // +0x20 // GUESS: heap buffer length
    unsigned char pad_0x24[0x03];
    unsigned char tag; // +0x27 // GUESS: heap flag and inline length tag
};

struct CommandPayload { // GUESS: opaque command payload subobject
    unsigned char unknown_0x00[0x20]; // +0x00
};

struct CPerformCharacterInteractionCommand {
    void* vtable; // +0x00 // GUESS: virtual table pointer
    unsigned char pad_0x08[0x18];
    TaggedReference* target; // +0x20 // GUESS: target reference
    CommandPayload payload; // +0x28 // GUESS: command payload subobject
};

struct InteractionContext; // GUESS: serialization context

struct PassedReference { // GUESS: resolved buffer pointer and length
    void* data; // +0x00 // GUESS: resolved data pointer
    unsigned int length; // +0x08 // GUESS: resolved data length
    unsigned char flag; // +0x0C // GUESS: reference flag byte
    unsigned char pad_0x0D[0x03];
};

extern "C" EU5_ABI void SerializeCommandPayload(InteractionContext* context, CommandPayload* payload); // GUESS: serializes the command payload
extern "C" EU5_ABI void Serializer_BeginField(InteractionContext* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(InteractionContext* context, unsigned int token); // GUESS: writes a serialization token
extern "C" EU5_ABI void Writer_WriteString(InteractionContext* context, PassedReference* reference, unsigned int flags); // GUESS: writes a resolved reference

extern "C" EU5_ABI unsigned long long PerformCharacterInteractionCommand_Serialize(CPerformCharacterInteractionCommand* command, InteractionContext* context); // GUESS: serializes the character interaction command
