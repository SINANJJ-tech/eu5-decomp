#include "ToggleAutoExpandCommand_Serialize.h"

// Returns immediately when entryCount is non-positive.
// Otherwise writes the list key, opens a nested block when nestingDepth is non-negative, writes each entry identifier followed by a separator, and closes the block when the prior nestingDepth was positive.
extern "C" EU5_ABI void ToggleAutoExpandCommand_Serialize(CToggleAutoExpandCommand* self, SerializationContext* context) // GUESS: serializes non-empty entry list as a block
{
    constexpr int kEntriesKey = 0x2759; // GUESS: key identifier for entryIds list
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kOpenBlockToken = 3; // GUESS: opens a block
    constexpr int kCloseBlockToken = 4; // GUESS: closes a block
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry
    constexpr int kSeparatorToken = 0x12; // GUESS: separates values

    const int count = self->entryCount;
    if (count <= 0) {
        return;
    }

    int* entryIds = self->entryIds;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kEntriesKey);
    Serializer_WriteToken(context, kAssignToken);

    int depth = context->nestingDepth;
    if (depth >= 0) {
        Serializer_WriteToken(context, kOpenBlockToken);
        Serializer_WriteToken(context, kSeparatorToken);
        depth = context->nestingDepth;
    }
    context->nestingDepth = depth + 1;

    for (int i = 0; i < count; ++i) {
        Serializer_WriteUInt32(context, entryIds[i]);
        Serializer_WriteToken(context, kSeparatorToken);
    }

    const int previousDepth = context->nestingDepth;
    context->nestingDepth = previousDepth - 1;
    if (previousDepth <= 0) {
        return;
    }

    Serializer_WriteToken(context, kCloseBlockToken);
    Serializer_WriteToken(context, kEndEntryToken);
}
