#include "CancelUnitAbility_Serialize.h"

// Saves the unit identifier unless it is -1. The value is read again after the tokens are written.
extern "C" EU5_ABI void CancelUnitAbility_Serialize(CCancelUnitAbility* self, void* writer) // GUESS: saves the object
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kUnitToken = 0x27F7; // "unit" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->unitId == kInvalidId) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnitToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->unitId);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
