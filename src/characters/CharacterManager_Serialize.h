#pragma once
#include "../common/abi.h"

struct CharacterSink; // GUESS: embedded sub-object with virtual serialization method

struct CharacterSinkVTable { // GUESS: virtual table for character sink
    void (EU5_ABI *unknown_00)();
    unsigned long long (EU5_ABI *writeState)(CharacterSink* sink, void* writer); // +0x08 // GUESS: writes sink state to writer
};

struct CharacterSink { // GUESS: embedded sub-object with virtual serialization method
    CharacterSinkVTable* vtable; // +0x00 // GUESS: virtual table pointer
};

struct CCharacterManager {
    unsigned long long unknown_00; // +0x00
    CharacterSink sink; // +0x08 // GUESS: embedded sink sub-object
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* writer, unsigned int tag); // GUESS: writes a tag or delimiter token
extern "C" EU5_ABI void Serializer_WriteCount(void* writer, unsigned int value); // GUESS: writes an unsigned 32-bit field value
extern "C" const unsigned int gCharacterManagerGlobalValue; // GUESS: global unsigned 32-bit value written during serialization

extern "C" EU5_ABI unsigned long long CharacterManager_Serialize(CCharacterManager* manager, void* writer); // GUESS: serializes global value and embedded sink state
