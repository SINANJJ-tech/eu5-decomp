#include "UpgradeArmyCommand_Serialize.h"

// Writes the command's linked identifier into args as a framed record.
// Returns immediately without writing anything if linkedId is -1.
extern "C" EU5_ABI void UpgradeArmyCommand_Serialize(CUpgradeArmyCommand* self, CommandArgs* args) { // GUESS: writes command data into args
    constexpr int kInvalidLinkedId = -1; // GUESS: sentinel for unset linked identifier
    constexpr int kUnknownToken27F7 = 0x27F7; // GUESS: record type identifier
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->linkedId == kInvalidLinkedId) {
        return;
    }

    Serializer_BeginField(args);
    Serializer_WriteToken(args, kUnknownToken27F7);
    Serializer_WriteToken(args, kAssignToken);
    Serializer_WriteUInt32(args, self->linkedId);
    return Serializer_WriteToken(args, kEndEntryToken);
}
