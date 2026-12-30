#pragma once
#include "../common/abi.h"

struct CEffectNode {
    unsigned char pad00[0x18];
    void* volatile fileData; // +0x18 // GUESS: first string heap pointer or inline buffer start
    unsigned int volatile fileLength; // +0x20 // GUESS: file name length when on the heap
    unsigned char pad24[3];
    unsigned char volatile fileFlags; // +0x27 // GUESS: file name flags and inline length
    void* volatile effectData; // +0x28 // GUESS: second string heap pointer or inline buffer start
    unsigned int volatile effectLength; // +0x30 // GUESS: effect name length when on the heap
    unsigned char pad34[3];
    unsigned char volatile effectFlags; // +0x37 // GUESS: effect name flags and inline length
};

struct StringSlice { // GUESS: non-owning string view passed to writer
    void* volatile data; // +0x00 // GUESS: pointer to string bytes
    unsigned int volatile length; // +0x08 // GUESS: string byte length
    unsigned char volatile flag; // +0x0C // GUESS: terminator or mode flag
    unsigned char pad0D[3];
};

extern "C" void EU5_ABI Serializer_BeginField(void* context); // GUESS: starts a serialized field entry
extern "C" unsigned long long EU5_ABI Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token
extern "C" void EU5_ABI Writer_WriteString(void* context, StringSlice* slice, unsigned int flags); // GUESS: writes a string slice

extern "C" unsigned long long EU5_ABI EffectNode_Serialize(CEffectNode* self, void* context); // GUESS: saves the object
