#include "DetachBlockadeCommand_Serialize.h"

// Writes the command's province identifier into the context as a framed record.
// Returns immediately without writing anything if provinceId is -1.
extern "C" EU5_ABI void DetachBlockadeCommand_Serialize(CDetachBlockadeCommand* self, GameContext* context) { // GUESS: writes command data into the context
    constexpr int kInvalidProvinceId = -1; // GUESS: sentinel for unset province identifier
    constexpr int kUnknownTag = 0x27F7; // GUESS: record type identifier
    constexpr int kUnknownCount = 1; // GUESS: number of following entries
    constexpr int kUnknownEndTag = 0x10; // GUESS: record terminator token

    if (self->provinceId == kInvalidProvinceId) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTag);
    Serializer_WriteToken(context, kUnknownCount);
    Serializer_WriteUInt32(context, self->provinceId);
    return Serializer_WriteToken(context, kUnknownEndTag);
}
