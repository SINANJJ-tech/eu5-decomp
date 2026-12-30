#include "RefillGarrisonCommand_Serialize.h"

// Checks whether the command's refill state is set (not -1).
// When set, writes a record header, field token, assignment token, the refill state integer, and a closing token to the context.
extern "C" EU5_ABI void RefillGarrisonCommand_Serialize(
    CRefillGarrisonCommand* self,
    RefillGarrisonContext* context) { // GUESS: serializes refill-garrison command state
    constexpr int kNoRefillPending = -1;
    constexpr int kUnknownToken27F7 = 0x27F7; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->refillState == kNoRefillPending) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownToken27F7);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->refillState);
    return Serializer_WriteToken(context, kEndEntryToken);
}
