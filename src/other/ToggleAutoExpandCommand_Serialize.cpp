#include "ToggleAutoExpandCommand_Serialize.h"

// Saves the list of buildings if there are any.
// Opens a block when nestingDepth is non-negative, writes each building identifier followed by a separator, and closes the block when nestingDepth was positive before.
extern "C" EU5_ABI void ToggleAutoExpandCommand_Serialize(CToggleAutoExpandCommand* self, SerializationContext* context) // GUESS: saves the object
{
    constexpr int kBuildingsToken = 0x2759; // "buildings" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kOpenBlockToken = 3; // GUESS: opens a block
    constexpr int kCloseBlockToken = 4; // GUESS: closes a block
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry
    constexpr int kSeparatorToken = 0x12; // GUESS: separates values

    const int count = self->buildingCount;
    if (count <= 0) {
        return;
    }

    int* buildingIds = self->buildingIds;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kBuildingsToken);
    Serializer_WriteToken(context, kAssignToken);

    int depth = context->nestingDepth;
    if (depth >= 0) {
        Serializer_WriteToken(context, kOpenBlockToken);
        Serializer_WriteToken(context, kSeparatorToken);
        depth = context->nestingDepth;
    }
    context->nestingDepth = depth + 1;

    for (int i = 0; i < count; ++i) {
        Serializer_WriteUInt32(context, buildingIds[i]);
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
