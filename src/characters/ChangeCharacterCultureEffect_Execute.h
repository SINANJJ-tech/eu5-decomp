#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;

struct Scope { // GUESS: script scope entry
    unsigned short kind; // +0x00 GUESS: scope type tag
    Byte unknown_02[6];
    unsigned long long payload; // +0x08 GUESS: scope payload holding object id

    Id idFor(unsigned short tag) const {
        return kind == tag ? static_cast<Id>(payload) : ~Id{0};
    }
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope pointer
};

struct Selector { // GUESS: culture scope selector
    Byte unknown_00;
};

struct ChangeCharacterCultureEffect {
    Byte unknown_00[16];
    Byte metadata[64]; // +0x10 GUESS: metadata passed to selector evaluation
    Selector culture; // +0x50 GUESS: target culture selector
};

struct Character { // GUESS: character game object
    Byte unknown_00[0x150];
    Id cultureId; // +0x150 GUESS: assigned culture identifier
};

struct Culture; // GUESS: culture game object

struct CultureVTable { // GUESS: virtual table for culture
    void* unknown_00;
    Byte (EU5_ABI *isValid)(Culture*); // +0x08 GUESS: returns nonzero if culture is valid
};

struct Culture { // GUESS: culture game object
    CultureVTable* vtable; // +0x00 GUESS: virtual method table pointer
    Id id; // +0x08 GUESS: culture identifier
};

struct Message { // GUESS: formatted diagnostic message buffer
    char text[512]; // +0x00 GUESS: formatted message bytes
    int length; // +0x200 GUESS: clamped message length
};

struct StringView { // GUESS: string slice passed to error reporting
    const char* text; // +0x00 GUESS: null-terminated text pointer
    unsigned length; // +0x08 GUESS: string length
    Byte flags; // +0x0c GUESS: string view flags
};

union Scratch { // GUESS: stack scratch storage for ids, scope, and diagnostic
    Id subject; // +0x00 GUESS: temporary character identifier
    Scope selection; // +0x00 GUESS: temporary evaluated culture scope
    Message diagnostic; // +0x00 GUESS: temporary diagnostic message
};

extern "C" int EU5_ABI FormatString(char* buffer, unsigned capacity, const char* format, const char* argument); // GUESS: formats a diagnostic message into a buffer
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for missing subject diagnostic
extern "C" const char kCultureKey[]; // GUESS: diagnostic label for missing culture
extern "C" unsigned EU5_ABI MeasureString(const char* text); // GUESS: returns the length of a C string
extern "C" void EU5_ABI ReportEffectError(ChangeCharacterCultureEffect* effect, StringView* view); // GUESS: reports an effect execution error
extern "C" Character* EU5_ABI Character_ResolveById(Id* id); // GUESS: looks up a character by identifier
extern "C" void EU5_ABI ScopeExpression_Evaluate(Selector* selector, Scope* output, Context* context, Byte* metadata, unsigned arg5, unsigned arg6); // GUESS: evaluates a selector into an output scope
extern "C" Culture* EU5_ABI ResolveCulture(Id* id); // GUESS: looks up a culture by identifier

extern "C" EU5_ABI Id ChangeCharacterCultureEffect_Execute(ChangeCharacterCultureEffect* self, Context* context); // GUESS: executes the change character culture effect
