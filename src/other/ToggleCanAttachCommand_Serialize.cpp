#include "ToggleCanAttachCommand_Serialize.h"

// Serializes the toggle can-attach command into the output context.
// Returns immediately when the target identifier is -1; otherwise writes the entry header, tokens, identifier, and terminator.
extern "C" EU5_ABI void ToggleCanAttachCommand_Serialize(CToggleCanAttachCommand* self, void* context) // GUESS: serializes the toggle can-attach command
{
    constexpr int kInvalidTargetId = -1; // GUESS: sentinel for unset target id
    constexpr unsigned int kUnknownToken27F7 = 0x27F7; // GUESS: target field token
    constexpr unsigned int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->targetId == kInvalidTargetId) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownToken27F7);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->targetId);
    Serializer_WriteToken(context, kEndEntryToken);
}
