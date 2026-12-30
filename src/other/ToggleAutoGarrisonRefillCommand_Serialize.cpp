#include "ToggleAutoGarrisonRefillCommand_Serialize.h"

// Writes the command's target identifier into the context as a framed record.
// Returns immediately without writing anything if autoGarrisonRefill is -1.
extern "C" EU5_ABI void ToggleAutoGarrisonRefillCommand_Serialize(CToggleAutoGarrisonRefillCommand* self, CommandContext* context) { // GUESS: writes command data into the context
    constexpr int kInvalidTarget = -1; // GUESS: sentinel for unset target
    constexpr int kUnknownTag = 0x27F7; // GUESS: record type identifier
    constexpr int kUnknownCount = 1; // GUESS: number of following entries
    constexpr int kUnknownEndTag = 0x10; // GUESS: record terminator token

    if (self->autoGarrisonRefill == kInvalidTarget) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTag);
    Serializer_WriteToken(context, kUnknownCount);
    Serializer_WriteUInt32(context, self->autoGarrisonRefill);
    return Serializer_WriteToken(context, kUnknownEndTag);
}
