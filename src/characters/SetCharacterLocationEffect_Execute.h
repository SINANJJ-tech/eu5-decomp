#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;

struct Scope { // GUESS: script scope entry
    unsigned short kind; // +0x00 GUESS: scope type tag
    Byte padding_02[6];
    Id id; // +0x08 GUESS: referenced object identifier
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope pointer
};

struct SetCharacterLocationEffect {
    Byte unknown_00[0x10];
    Byte source[0x30]; // +0x10 GUESS: source context data for selector
    Byte selector[1]; // +0x40 GUESS: start of location selector
};

struct Character; // GUESS: character game object
struct Location; // GUESS: location game object

struct CharacterVTable { // GUESS: virtual table for character
    void* unknown_00;
    Byte (EU5_ABI *isValid)(Character*); // +0x08 GUESS: returns nonzero if character is valid
};

struct LocationVTable { // GUESS: virtual table for location
    void* unknown_00[12];
    Byte (EU5_ABI *isValid)(Location*); // +0x60 GUESS: returns nonzero if location is valid
};

struct Character { // GUESS: character game object
    CharacterVTable* vtable; // +0x00 GUESS: virtual method table pointer
    Byte unknown_08[0x15a];
    unsigned short location; // +0x162 GUESS: assigned location identifier
};

static_assert(__builtin_offsetof(Character, location) == 0x162);

struct Location { // GUESS: location game object
    LocationVTable* vtable; // +0x00 GUESS: virtual method table pointer
    Byte unknown_08[0x18];
    Id id; // +0x20 GUESS: location identifier
};

struct Message { // GUESS: formatted diagnostic message buffer
    char text[512]; // +0x00 GUESS: formatted message bytes
    int length; // +0x200 GUESS: clamped message length
};

union Scratch { // GUESS: stack scratch storage for id and diagnostic message
    Id id; // +0x00 GUESS: temporary character identifier
    Message message; // +0x00 GUESS: temporary diagnostic message
};

struct StringView { // GUESS: string slice passed to error reporting
    const char* text; // +0x00 GUESS: null-terminated text pointer
    unsigned length; // +0x08 GUESS: string length
    Byte flags; // +0x0c GUESS: string view flags
};

extern "C" int EU5_ABI FormatString(char* buffer, unsigned capacity, const char* format, const char* argument); // GUESS: formats a diagnostic message into a buffer
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for missing subject diagnostic
extern "C" unsigned EU5_ABI MeasureString(const char* text); // GUESS: returns the length of a C string
extern "C" void EU5_ABI ReportEffectError(SetCharacterLocationEffect* effect, StringView* view); // GUESS: reports an effect execution error
extern "C" Character* EU5_ABI Character_ResolveById(Id* id); // GUESS: looks up a character by identifier
extern "C" Location* EU5_ABI SelectLocation(Byte* selector, Context* context, Byte* source); // GUESS: evaluates the location selector
extern "C" const char kScopeLabel[]; // GUESS: diagnostic label for invalid character scope
extern "C" const char kTargetLabel[]; // GUESS: diagnostic label for invalid target location

extern "C" EU5_ABI void SetCharacterLocationEffect_Execute(SetCharacterLocationEffect* self, Context* context); // GUESS: executes the set character location effect
