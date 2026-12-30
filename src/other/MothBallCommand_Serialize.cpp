#include "MothBallCommand_Serialize.h"

// Writes the command's item reference into the context as a framed record.
// Returns immediately without writing anything if itemRef is -1.
extern "C" EU5_ABI void MothBallCommand_Serialize(CMothBallCommand* self, MothBallContext* context) { // GUESS: writes command data into the context
    constexpr int kInvalidItemRef = -1; // GUESS: sentinel for unset item reference
    constexpr int kUnknownTag = 0x27F7; // GUESS: record type identifier
    constexpr int kUnknownCount = 1; // GUESS: number of following entries
    constexpr int kUnknownEndTag = 0x10; // GUESS: record terminator token

    if (self->itemRef == kInvalidItemRef) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTag);
    Serializer_WriteToken(context, kUnknownCount);
    Serializer_WriteUInt32(context, self->itemRef);
    return Serializer_WriteToken(context, kUnknownEndTag);
}
