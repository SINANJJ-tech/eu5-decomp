#include "UpgradeSubUnitCommand_Serialize.h"

// Serializes the upgrade subunit command into the output context.
// Returns immediately when the subunit identifier is -1; otherwise writes the entry header, tokens, identifier, and terminator.
extern "C" EU5_ABI void UpgradeSubUnitCommand_Serialize(CUpgradeSubUnitCommand* self, WriteContext* context) // GUESS: serializes the upgrade subunit command
{
    constexpr int kInvalidSubUnitId = -1; // GUESS: sentinel for unset subunit id
    constexpr int kSubUnitToken = 0x2D33; // "sub_unit" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->subUnitId == kInvalidSubUnitId) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kSubUnitToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->subUnitId);
    return Serializer_WriteToken(context, kEndEntryToken);
}
