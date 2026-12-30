#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;
using Amount = long long;

struct Scope { // GUESS: script scope entry
    unsigned short kind; // +0x00 GUESS: scope type tag
    Byte padding_02[6];
    Id id; // +0x08 GUESS: referenced object identifier
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope pointer
};

struct RemovePopAllegianceEffect;

template <class T>
struct ValidityVTable { // GUESS: virtual table with validity check
    void* unknown_00;
    Byte (EU5_ABI *isValid)(T*); // +0x08 GUESS: returns nonzero if object is valid
};

struct Allegiance { // GUESS: allegiance group game object
    ValidityVTable<Allegiance>* vtable; // +0x00 GUESS: virtual method table pointer
};

struct Pop { // GUESS: population unit game object
    ValidityVTable<Pop>* vtable; // +0x00 GUESS: virtual method table pointer
    Byte unknown_08[0xf0];
    volatile Amount commitment; // +0xf8 GUESS: pop commitment value
    Byte unknown_100[8];
    volatile Amount rating; // +0x108 GUESS: clamped pop rating value
    Byte unknown_110[0x28];
    Id allegianceId; // +0x138 GUESS: allegiance group identifier
};

static_assert(__builtin_offsetof(Pop, allegianceId) == 0x138);

struct Message { // GUESS: formatted diagnostic message buffer
    char text[512]; // +0x00 GUESS: formatted message bytes
    int length; // +0x200 GUESS: clamped message length
};

union Scratch { // GUESS: stack scratch storage for id and diagnostic message
    Id id; // +0x00 GUESS: temporary pop identifier
    Message message; // +0x00 GUESS: temporary diagnostic message
};

struct StringView { // GUESS: string slice passed to error reporting
    const char* text; // +0x00 GUESS: null-terminated text pointer
    unsigned length; // +0x08 GUESS: string length
    Byte flags; // +0x0c GUESS: string view flags
};

extern "C" int EU5_ABI FormatString(char* buffer, unsigned capacity, const char* format, const char* argument); // GUESS: formats a diagnostic message into a buffer
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for missing subject diagnostic
extern "C" const char kPopLabel[]; // GUESS: diagnostic label for missing pop
extern "C" unsigned EU5_ABI MeasureString(const char* text); // GUESS: returns the length of a C string
extern "C" void EU5_ABI ReportEffectError(RemovePopAllegianceEffect* effect, StringView* view); // GUESS: reports an effect execution error
extern "C" Pop* EU5_ABI Pop_ResolveById(Id* id); // GUESS: looks up a pop by identifier
extern "C" Allegiance* EU5_ABI ResolveLinkedObject(Id* id); // GUESS: looks up an allegiance group by identifier
extern "C" void EU5_ABI DetachPopFromAllegiance(Allegiance* allegiance, Pop* pop, Byte flag); // GUESS: detaches a pop from its allegiance group
extern "C" void EU5_ABI RecalculatePopRating(Pop* pop, Amount* output, unsigned flags); // GUESS: recalculates the pop's rating value

extern "C" EU5_ABI void RemovePopAllegianceEffect_Execute(RemovePopAllegianceEffect* self, Context* context); // GUESS: executes the remove pop allegiance effect
