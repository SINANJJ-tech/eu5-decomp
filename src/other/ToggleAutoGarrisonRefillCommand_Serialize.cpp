#include "ToggleAutoGarrisonRefillCommand_Serialize.h"

// Saves the unit identifier unless it is -1.
extern "C" EU5_ABI void ToggleAutoGarrisonRefillCommand_Serialize(CToggleAutoGarrisonRefillCommand* self, CommandContext* context) { // GUESS: saves the object
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kUnitToken = 0x27F7; // "unit" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->unitId == kInvalidId) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnitToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->unitId);
    return Serializer_WriteToken(context, kEndEntryToken);
}
