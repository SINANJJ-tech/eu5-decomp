#pragma once
#include "../common/abi.h"

struct CResetCharacterLocationEffect {
};

struct ScopeObject { // GUESS: tagged scope object
    unsigned short type;    // +0x00 // GUESS: scope type tag
    unsigned char pad02[6];
    unsigned int objectId;  // +0x08 // GUESS: referenced object ID
};

static_assert(__builtin_offsetof(ScopeObject, type) == 0x00);
static_assert(__builtin_offsetof(ScopeObject, objectId) == 0x08);

struct EffectContext { // GUESS: effect execution context
    const ScopeObject* scope; // +0x00 // GUESS: current target scope
};

static_assert(__builtin_offsetof(EffectContext, scope) == 0x00);

struct Character;

struct CharacterVtable { // GUESS: vtable for Character
    void* unknown_00;                            // +0x00
    bool (EU5_ABI *isValid)(Character* self);    // +0x08 // GUESS: checks whether character is valid
};

static_assert(__builtin_offsetof(CharacterVtable, unknown_00) == 0x00);
static_assert(__builtin_offsetof(CharacterVtable, isValid) == 0x08);

struct Character { // GUESS: game character object
    const CharacterVtable* vtable; // +0x00 // GUESS: vtable pointer
    unsigned char pad08[0x15A];
    unsigned short locationId;     // +0x162 // GUESS: character location ID
};

static_assert(__builtin_offsetof(Character, vtable) == 0x00);
static_assert(__builtin_offsetof(Character, locationId) == 0x162);

struct FixedString512 { // GUESS: fixed-capacity 512-byte string buffer
    char data[512]; // +0x00 // GUESS: text buffer
    int length;     // +0x200 // GUESS: formatted string length
};

static_assert(__builtin_offsetof(FixedString512, data) == 0x00);
static_assert(__builtin_offsetof(FixedString512, length) == 0x200);
static_assert(sizeof(FixedString512) == 0x204);

struct StringView { // GUESS: non-owning string view
    const char* data;       // +0x00 // GUESS: pointer to string bytes
    unsigned int length;    // +0x08 // GUESS: byte length of string
    unsigned char flags;    // +0x0C // GUESS: string view flags
    unsigned char pad0D[3];
};

static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, length) == 0x08);
static_assert(__builtin_offsetof(StringView, flags) == 0x0C);
static_assert(sizeof(StringView) == 0x10);

extern "C" EU5_ABI Character* Character_ResolveById(const unsigned int* characterId); // GUESS: resolves a character by ID
extern "C" EU5_ABI int FormatString(char* buffer, unsigned long long capacity, const char* format, ...); // GUESS: formats text into a buffer
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: returns length of a null-terminated string
extern "C" EU5_ABI void ReportEffectError(CResetCharacterLocationEffect* effect, const StringView* message); // GUESS: reports an effect error message

extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for null scope error
extern "C" const char kScopeLabel[];      // GUESS: label string for scope argument

extern "C" EU5_ABI void ResetCharacterLocationEffect_Execute(
    CResetCharacterLocationEffect* self,
    EffectContext* context
); // GUESS: clears target character location or reports an error
