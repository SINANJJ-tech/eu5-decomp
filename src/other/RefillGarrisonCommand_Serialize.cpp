#include "RefillGarrisonCommand_Serialize.h"

// Checks whether the command's refill state is set (not -1).
// When set, writes a record header, field token, assignment token, the refill state integer, and a closing token to the context.
extern "C" EU5_ABI void RefillGarrisonCommand_Serialize(
    CRefillGarrisonCommand* self,
    RefillGarrisonContext* context) { // GUESS: serializes refill-garrison command state
    constexpr int kNoRefillPending = -1;
    constexpr int kUnknownFieldToken = 0x27F7;
    constexpr int kUnknownAssignToken = 1;
    constexpr int kUnknownEndToken = 0x10;

    if (self->refillState == kNoRefillPending) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownFieldToken);
    Serializer_WriteToken(context, kUnknownAssignToken);
    Serializer_WriteUInt32(context, self->refillState);
    return Serializer_WriteToken(context, kUnknownEndToken);
}
