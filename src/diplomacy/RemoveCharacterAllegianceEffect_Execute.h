#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;

struct Scope { // GUESS: script scope entry
    unsigned short kind; // +0x00 GUESS: scope type tag
    Byte unknown_02[6];
    Id id; // +0x08 GUESS: referenced object identifier
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope pointer
};

struct Object; // GUESS: base identifiable game object

struct ObjectVTable { // GUESS: virtual table for identifiable object
    void* unknown_00;
    Byte (EU5_ABI *isValid)(Object*); // +0x08 GUESS: returns nonzero if object is valid
};

struct Object { // GUESS: base identifiable game object
    ObjectVTable* vtable; // +0x00 GUESS: virtual method table pointer
    Id id; // +0x08 GUESS: object identifier

    bool isValid() { return vtable->isValid(this) != 0; }
};

struct CharacterData { // GUESS: character mutable data block
    Byte unknown_00[0x1c0];
    Id allegianceId; // +0x1c0 GUESS: rebel allegiance identifier
};

struct Character { // GUESS: character game object
    Object object; // +0x00 GUESS: base object header
    Byte unknown_10[0x190 - sizeof(Object)];
    CharacterData* data; // +0x190 GUESS: optional character data pointer
};

struct Rebel { // GUESS: rebel faction game object
    Byte unknown_00[0x180];
    Id* volatile supporters; // +0x180 GUESS: array of supporter character identifiers
    unsigned unknown_188;
    volatile int supporterCount; // +0x18c GUESS: number of supporter entries
};

extern "C" CharacterData* gFallbackCharacterStats; // GUESS: fallback character data when pointer is null
extern "C" Character* EU5_ABI Character_ResolveById(Id* id); // GUESS: looks up a character by identifier
extern "C" Object* EU5_ABI Rebel_ResolveById(Id* id); // GUESS: looks up a rebel object for validation
extern "C" Rebel* EU5_ABI Rebel_ResolveById2(Id* id); // GUESS: looks up a rebel object for mutation
extern "C" Object* gFallbackAllegiance; // GUESS: replacement object supplying cleared allegiance id
extern "C" void EU5_ABI SetCharacterAllegiance(Character* character, Id allegianceId); // GUESS: updates a character's allegiance identifier

extern "C" EU5_ABI void RemoveCharacterAllegianceEffect_Execute(void*, Context* context); // GUESS: executes the remove character allegiance effect
