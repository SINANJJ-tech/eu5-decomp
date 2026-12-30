#include "CancelUnitAbility_Serialize.h"

// Does nothing if abilityId is -1.
// Otherwise writes the ability identifier entry to the writer context, re-reading abilityId after the header tokens are written.
extern "C" EU5_ABI void CancelUnitAbility_Serialize(CCancelUnitAbility* self, void* writer) // GUESS: serializes ability identifier when set
{
    constexpr int kInvalidAbilityId = -1; // GUESS: sentinel for unset ability identifier
    constexpr int kUnknownToken27F7 = 0x27F7; // GUESS: key identifier for abilityId
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->abilityId == kInvalidAbilityId) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken27F7);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->abilityId);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
