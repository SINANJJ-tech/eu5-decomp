#pragma once
#include "../common/abi.h"

struct CProvinceBasedTacticalMilitaryObjective {
    void* vtable;      // +0x00 GUESS: virtual method table pointer
    char pad_08[0x08];
    int* provinceIds;  // +0x10 GUESS: pointer to province ID array
    char pad_18[0x04];
    int provinceCount; // +0x1C GUESS: number of province IDs
};

struct SerializerContext { // GUESS: text or token serializer state
    char pad_00[0x18];
    int nestingDepth; // +0x18 GUESS: block nesting depth counter
};

enum SerializerToken : int { // GUESS: serializer control token identifiers
    kAssignToken = 1,          // GUESS: field assignment token
    kOpenBlockToken = 3,       // GUESS: begin block token
    kCloseBlockToken = 4,      // GUESS: end block token
    kEndEntryToken = 0x10,     // GUESS: end field token
    kSeparatorToken = 0x12,    // GUESS: element separator token
    kUnknownFieldKey = 0x6B7,  // GUESS: field key for province ID list
};

static_assert(__builtin_offsetof(CProvinceBasedTacticalMilitaryObjective, provinceIds) == 0x10);
static_assert(__builtin_offsetof(CProvinceBasedTacticalMilitaryObjective, provinceCount) == 0x1C);
static_assert(__builtin_offsetof(SerializerContext, nestingDepth) == 0x18);

extern "C" EU5_ABI void Serializer_BeginField(SerializerContext* context);               // GUESS: starts a new serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerContext* context, int token);    // GUESS: writes a serializer control or key token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerContext* context, int value);      // GUESS: writes an integer value to the serializer

extern "C" EU5_ABI void ProvinceBasedTacticalMilitaryObjective_Serialize(
    CProvinceBasedTacticalMilitaryObjective* self,
    SerializerContext* context); // GUESS: serializes the objective province ID list
