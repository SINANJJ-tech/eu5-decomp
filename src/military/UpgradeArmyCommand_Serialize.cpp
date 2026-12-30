#include "UpgradeArmyCommand_Serialize.h"

// Saves the unit identifier unless it is -1.
extern "C" EU5_ABI void UpgradeArmyCommand_Serialize(CUpgradeArmyCommand* self, CommandArgs* args) { // GUESS: saves the object
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kUnitToken = 0x27F7; // "unit" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->unitId == kInvalidId) {
        return;
    }

    Serializer_BeginField(args);
    Serializer_WriteToken(args, kUnitToken);
    Serializer_WriteToken(args, kAssignToken);
    Serializer_WriteUInt32(args, self->unitId);
    return Serializer_WriteToken(args, kEndEntryToken);
}
