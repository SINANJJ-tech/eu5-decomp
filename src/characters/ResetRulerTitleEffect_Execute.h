#pragma once
#include "../common/abi.h"

using Byte = unsigned char; // GUESS: 8-bit unsigned byte alias
using ObjectId = unsigned int; // GUESS: 32-bit object identifier alias
using TaggedWord = unsigned long long; // GUESS: 64-bit tagged pointer or value alias

struct Scope { // GUESS: tagged script scope value
    unsigned short kind; // +0x00, GUESS: scope type discriminator
    Byte pad_02[6];
    TaggedWord payload; // +0x08, GUESS: scope value payload
};

struct EffectContext { // GUESS: execution context holding current scope
    Scope* current; // +0x00, GUESS: active scope pointer
};

struct CResetRulerTitleEffect;
struct Character; // GUESS: character game object

struct CharacterVTable { // GUESS: virtual method table for Character
    void* unknown_00; // +0x00
    Byte (EU5_ABI *isValid)(Character* self); // +0x08, GUESS: returns non-zero when character is valid
};

struct Character { // GUESS: character game object
    CharacterVTable* vtable; // +0x00, GUESS: virtual table pointer
    ObjectId id; // +0x08, GUESS: character identifier
    Byte pad_0c[0x44];
    TaggedWord taggedRealms; // +0x50, GUESS: tagged inline realm ID or realm list pointer
};

struct RealmList { // GUESS: header preceding an array of realm IDs
    short count; // +0x00, GUESS: number of realm IDs following header
    unsigned short unknown_02; // +0x02
};

struct TitleString { // GUESS: small-string-optimized ruler title string
    union {
        struct {
            char* buffer; // +0x00, GUESS: heap buffer pointer
            volatile int length; // +0x08, GUESS: current string length
            unsigned int capacityFlags; // +0x0C, GUESS: buffer capacity and storage flags
        } external; // GUESS: heap-allocated string storage
        struct {
            volatile char text[15]; // +0x00, GUESS: inline character buffer
            volatile Byte flags; // +0x0F, GUESS: inline length and storage flags
        } small; // GUESS: inline small-string storage
    };

    void clear() {
        constexpr Byte kExternalStorageBit = 0x80u;
        constexpr unsigned int kCapacityMask = 0x3FFFFFFFu;
        constexpr Byte kSmallFlagPreserveMask = 0x10u;

        Byte flags = reinterpret_cast<const volatile Byte*>(this)[15];
        if (flags & kExternalStorageBit) {
            int end = (external.capacityFlags & kCapacityMask) ? 0 : -1;
            external.length = end;
            external.buffer[end] = 0;
        } else {
            small.flags = static_cast<Byte>(flags & kSmallFlagPreserveMask);
            small.text[0] = 0;
        }
    }
};

struct RulerEntry { // GUESS: ruler record stored in a realm
    ObjectId characterId; // +0x00, GUESS: character ID of the ruler
    ObjectId unknown_04; // +0x04
    TitleString title; // +0x08, GUESS: custom title string for the ruler
    Byte pad_18[32];
};

struct Realm { // GUESS: realm object containing ruler entries
    Byte pad_00[24];
    RulerEntry* rulers; // +0x18, GUESS: array of ruler entries
    ObjectId unknown_20; // +0x20
    int rulerCount; // +0x24, GUESS: number of ruler entries
    Byte pad_28[16];
    Byte isBlocked; // +0x38, GUESS: non-zero when realm cannot be modified
};

struct DiagnosticBuffer { // GUESS: formatted diagnostic text buffer
    char text[512]; // +0x000, GUESS: null-terminated message buffer
    int length; // +0x200, GUESS: clamped message length
};

union ExecutionScratch { // GUESS: stack scratch reused for ID lookup and diagnostics
    ObjectId key; // +0x00, GUESS: lookup key passed by pointer
    DiagnosticBuffer diagnostic; // +0x00, GUESS: diagnostic formatting buffer
};

struct StringView { // GUESS: pointer and length view of a string
    const char* text; // +0x00, GUESS: pointer to character data
    unsigned int length; // +0x08, GUESS: length in bytes
    Byte flags; // +0x0C, GUESS: view flags
};

extern "C" EU5_ABI Character* Character_ResolveById(ObjectId* id); // GUESS: resolves character ID to Character
extern "C" EU5_ABI Realm* ResolveRealm(ObjectId* id); // GUESS: resolves realm ID to Realm
extern "C" EU5_ABI void AbortOnBlockedRealm(); // GUESS: aborts when a realm is blocked
extern "C" EU5_ABI int FormatString(char* buffer, unsigned int capacity, const char* format, const char* arg); // GUESS: formats message into buffer
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: computes length of C string
extern "C" EU5_ABI void ReportEffectError(CResetRulerTitleEffect* effect, StringView* message); // GUESS: reports missing scope diagnostic
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for missing scope diagnostic
extern "C" const char kScopeLabel[]; // GUESS: scope name argument for missing scope diagnostic

extern "C" EU5_ABI void ResetRulerTitleEffect_Execute( // GUESS: clears ruler title for scoped character
    CResetRulerTitleEffect* effect,
    EffectContext* context);
