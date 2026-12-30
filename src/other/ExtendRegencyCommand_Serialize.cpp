#include "ExtendRegencyCommand_Serialize.h"

// Writes the command's target identifier into the context as a framed record.
// Returns immediately without writing anything if targetId is -1.
extern "C" EU5_ABI void ExtendRegencyCommand_Serialize(CExtendRegencyCommand* self, void* context) { // GUESS: writes command data into the context
    constexpr int kInvalidTargetId = -1; // GUESS: sentinel for unset target identifier
    constexpr int kUnknownTag = 0x2CD7; // GUESS: record type identifier
    constexpr int kUnknownCount = 1; // GUESS: number of following entries
    constexpr int kUnknownEndTag = 0x10; // GUESS: record terminator token

    if (self->targetId == kInvalidTargetId) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTag);
    Serializer_WriteToken(context, kUnknownCount);
    Serializer_WriteUInt32(context, self->targetId);
    return Serializer_WriteToken(context, kUnknownEndTag);
}
