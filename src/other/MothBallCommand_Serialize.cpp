#include "MothBallCommand_Serialize.h"

// Writes the command's item reference into the context as a framed record.
// Returns immediately without writing anything if itemRef is -1.
extern "C" EU5_ABI void MothBallCommand_Serialize(CMothBallCommand* self, MothBallContext* context) { // GUESS: writes command data into the context
    constexpr int kInvalidItemRef = -1; // GUESS: sentinel for unset item reference
    constexpr int kUnknownToken27F7 = 0x27F7; // GUESS: record type identifier
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->itemRef == kInvalidItemRef) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownToken27F7);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->itemRef);
    return Serializer_WriteToken(context, kEndEntryToken);
}
