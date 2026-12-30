#pragma once
#include "../common/abi.h"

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

struct ParserState { // GUESS: script parser lookup state
    unsigned char pad00[0x70];
    void* lookupContext; // +0x70 // GUESS: lookup context pointer
};

static_assert(__builtin_offsetof(ParserState, lookupContext) == 0x70);

struct ScriptParseContext { // GUESS: script parser context
    unsigned char pad00[0x20];
    ParserState* state;            // +0x20 // GUESS: parser state pointer
    unsigned char pad28[0xA8];
    const char* tokenData;         // +0xD0 // GUESS: current token string pointer
    unsigned char padD8[0x04];
    unsigned int tokenSizeWithNul; // +0xDC // GUESS: token byte count including trailing null
};

static_assert(__builtin_offsetof(ScriptParseContext, state) == 0x20);
static_assert(__builtin_offsetof(ScriptParseContext, tokenData) == 0xD0);
static_assert(__builtin_offsetof(ScriptParseContext, tokenSizeWithNul) == 0xDC);

struct CategoryField;

struct CategoryFieldVtable { // GUESS: vtable for CategoryField
    void* unknown_00; // +0x00
    void* unknown_08; // +0x08
    void* unknown_10; // +0x10
    void (EU5_ABI *parseFromString)(
        CategoryField* self,
        StringView* tokenView,
        void** lookupContext
    ); // +0x18 // GUESS: parses category field from a string view
};

static_assert(__builtin_offsetof(CategoryFieldVtable, parseFromString) == 0x18);

struct CategoryField { // GUESS: polymorphic unit category field
    const CategoryFieldVtable* vtable; // +0x00 // GUESS: vtable pointer
};

static_assert(__builtin_offsetof(CategoryField, vtable) == 0x00);

struct NumericField { // GUESS: numeric subunit count field
    unsigned char unknown_00[1];
};

struct CCreateNumSubUnitOfCategoryEffect {
    unsigned char pad00[0x40];
    CategoryField categoryField; // +0x40 // GUESS: unit category field subobject
    unsigned char pad48[0x80];
    NumericField numericField;   // +0xC8 // GUESS: numeric count field subobject
};

static_assert(__builtin_offsetof(CCreateNumSubUnitOfCategoryEffect, categoryField) == 0x40);
static_assert(__builtin_offsetof(CCreateNumSubUnitOfCategoryEffect, numericField) == 0xC8);

extern "C" EU5_ABI void ParseNumericField(
    NumericField* field,
    ScriptParseContext* context,
    unsigned int mode
); // GUESS: parses numeric field from script context

extern "C" const char kEmptyString[]; // GUESS: empty null-terminated string

extern "C" EU5_ABI void CreateNumSubUnitOfCategoryEffect_ParseField(
    CCreateNumSubUnitOfCategoryEffect* self,
    ScriptParseContext* context,
    unsigned int tokenId
); // GUESS: parses a script field matching tokenId
