#include "UpgradeArmyCommand_Serialize.h"

// Writes the command's linked identifier into args as a framed record.
// Returns immediately without writing anything if linkedId is -1.
extern "C" EU5_ABI void UpgradeArmyCommand_Serialize(CUpgradeArmyCommand* self, CommandArgs* args) { // GUESS: writes command data into args
    constexpr int kInvalidLinkedId = -1; // GUESS: sentinel for unset linked identifier
    constexpr int kUnknownTag = 0x27F7; // GUESS: record type identifier
    constexpr int kUnknownCount = 1; // GUESS: number of following entries
    constexpr int kUnknownEndTag = 0x10; // GUESS: record terminator token

    if (self->linkedId == kInvalidLinkedId) {
        return;
    }

    Serializer_BeginField(args);
    Serializer_WriteToken(args, kUnknownTag);
    Serializer_WriteToken(args, kUnknownCount);
    Serializer_WriteUInt32(args, self->linkedId);
    return Serializer_WriteToken(args, kUnknownEndTag);
}
