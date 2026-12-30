#pragma once
#include "../common/abi.h"

struct CCancelUnitAbility {
    void* vtable; // +0x00 GUESS: virtual method table pointer
    char pad08[0x18];
    int abilityId; // +0x20 GUESS: unit ability identifier
};

static_assert(__builtin_offsetof(CCancelUnitAbility, abilityId) == 0x20, "abilityId must be at +0x20");

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, int token); // GUESS: writes a format token or key identifier
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit signed integer

extern "C" EU5_ABI void CancelUnitAbility_Serialize(CCancelUnitAbility* self, void* writer); // GUESS: serializes ability identifier when set
