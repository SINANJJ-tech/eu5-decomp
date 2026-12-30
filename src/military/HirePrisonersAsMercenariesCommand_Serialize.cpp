#include "HirePrisonersAsMercenariesCommand_Serialize.h"

// Saves the unit identifier unless it is -1.
extern "C" EU5_ABI void HirePrisonersAsMercenariesCommand_Serialize(CHirePrisonersAsMercenariesCommand* self, void* context) // GUESS: saves the object
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr unsigned int kUnitToken = 0x27F7u; // "unit" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->unitId == kInvalidId) {
        return;
    }

    Serializer_BeginField(context, context);
    Serializer_WriteToken(context, kUnitToken);
    Serializer_WriteToken(context, kAssignToken);

    int unitId = self->unitId;
    Serializer_WriteUInt32(context, unitId);

    return Serializer_WriteToken(context, kEndEntryToken);
}
