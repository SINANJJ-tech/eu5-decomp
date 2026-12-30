#include "HirePrisonersAsMercenariesCommand_Serialize.h"

// Serializes the hire prisoners as mercenaries command into the output context.
// Returns immediately when the target identifier is -1; otherwise writes the entry header, tokens, identifier, and terminator.
extern "C" EU5_ABI void HirePrisonersAsMercenariesCommand_Serialize(CHirePrisonersAsMercenariesCommand* self, void* context) // GUESS: serializes the hire prisoners as mercenaries command
{
    constexpr int kInvalidTargetId = -1; // GUESS: sentinel for unset target id
    constexpr unsigned int kUnknownToken27F7 = 0x27F7u; // GUESS: target field token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->targetId == kInvalidTargetId) {
        return;
    }

    Serializer_BeginField(context, context);
    Serializer_WriteToken(context, kUnknownToken27F7);
    Serializer_WriteToken(context, kAssignToken);

    int targetId = self->targetId;
    Serializer_WriteUInt32(context, targetId);

    return Serializer_WriteToken(context, kEndEntryToken);
}
