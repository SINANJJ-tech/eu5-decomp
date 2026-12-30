#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

constexpr u32 kInvalidCharacterId = 0xFFFFFFFFU; // GUESS: sentinel for invalid character id
constexpr u16 kCharacterScopeTag = 0x000BU;      // GUESS: scope type tag for a character
constexpr u64 kErrorBufferCapacity = 0x200ULL;   // GUESS: error message buffer capacity
constexpr i32 kErrorMaxLength = 0x1FF;           // GUESS: maximum formatted error length

struct CResetCharacterReligiousFigureEffect;

struct ScopeValue { // GUESS: tagged scope payload
    u16 typeTag;  // +0x00 // GUESS: scope type identifier
    u8 pad_02[6]; // +0x02
    u32 objectId; // +0x08 // GUESS: referenced object identifier
};
static_assert(__builtin_offsetof(ScopeValue, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, objectId) == 0x08);
static_assert(sizeof(ScopeValue) == 0x0C);

struct EffectContext { // GUESS: effect execution context
    const ScopeValue* scope; // +0x00 // GUESS: current scope value
};
static_assert(__builtin_offsetof(EffectContext, scope) == 0x00);
static_assert(sizeof(EffectContext) == 0x08);

struct Character; // GUESS: character game object

struct CharacterVTable { // GUESS: character virtual table
    void* unknown_00;                            // +0x00
    bool (EU5_ABI *isValid)(Character* self);    // +0x08 // GUESS: checks whether character is valid
};
static_assert(__builtin_offsetof(CharacterVTable, unknown_00) == 0x00);
static_assert(__builtin_offsetof(CharacterVTable, isValid) == 0x08);
static_assert(sizeof(CharacterVTable) == 0x10);

struct Character { // GUESS: character game object
    const CharacterVTable* vtable; // +0x00 // GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(Character, vtable) == 0x00);
static_assert(sizeof(Character) == 0x08);

struct FixedString512 { // GUESS: fixed-capacity stack string buffer
    char data[512]; // +0x000 // GUESS: character buffer
    i32 length;     // +0x200 // GUESS: formatted string length
};
static_assert(__builtin_offsetof(FixedString512, data) == 0x000);
static_assert(__builtin_offsetof(FixedString512, length) == 0x200);
static_assert(sizeof(FixedString512) == 0x204);

struct ErrorStringView { // GUESS: non-owning error string view
    const char* data; // +0x00 // GUESS: message text pointer
    u32 length;       // +0x08 // GUESS: message text length
    u8 isOwned;       // +0x0C // GUESS: ownership flag
    u8 pad_0d[3];     // +0x0D
};
static_assert(__builtin_offsetof(ErrorStringView, data) == 0x00);
static_assert(__builtin_offsetof(ErrorStringView, length) == 0x08);
static_assert(__builtin_offsetof(ErrorStringView, isOwned) == 0x0C);
static_assert(sizeof(ErrorStringView) == 0x10);

extern "C" EU5_ABI Character* Character_ResolveById(const u32* characterId); // GUESS: resolves character pointer from id
extern "C" EU5_ABI void SetCharacterReligiousFigure(Character* character, void* religiousFigure); // GUESS: assigns religious figure on character
extern "C" EU5_ABI i32 FormatString(char* buffer, u64 capacity, const char* format, ...); // GUESS: formats text into fixed buffer
extern "C" EU5_ABI u32 MeasureString(const char* text); // GUESS: computes length of null-terminated string
extern "C" EU5_ABI void ReportEffectError(CResetCharacterReligiousFigureEffect* self, const ErrorStringView* message); // GUESS: reports an effect execution error
extern "C" void* const kDefaultReligiousFigure; // GUESS: default or null religious figure pointer
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for null scope error
extern "C" const char kScopeLabel[]; // GUESS: label text for missing scope

extern "C" EU5_ABI void ResetCharacterReligiousFigureEffect_Execute(CResetCharacterReligiousFigureEffect* effect, const EffectContext* context); // GUESS: resets the scoped character's religious figure
