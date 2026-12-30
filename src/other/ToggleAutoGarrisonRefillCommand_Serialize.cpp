#include "ToggleAutoGarrisonRefillCommand_Serialize.h"

// Writes the command's target identifier into the context as a framed record.
// Returns immediately without writing anything if autoGarrisonRefill is -1.
extern "C" EU5_ABI void ToggleAutoGarrisonRefillCommand_Serialize(CToggleAutoGarrisonRefillCommand* self, CommandContext* context) { // GUESS: writes command data into the context
    constexpr int kInvalidTarget = -1; // GUESS: sentinel for unset target
    constexpr int kUnknownToken27F7 = 0x27F7; // GUESS: record type identifier
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->autoGarrisonRefill == kInvalidTarget) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownToken27F7);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->autoGarrisonRefill);
    return Serializer_WriteToken(context, kEndEntryToken);
}
