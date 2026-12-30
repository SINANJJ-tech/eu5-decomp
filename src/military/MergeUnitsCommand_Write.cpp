#include "MergeUnitsCommand_Write.h"

constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
constexpr int kUnitToken = 0x27F7; // "unit" in the game's token table
constexpr int kArmiesToken = 0x296B; // "armies" in the game's token table
constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
constexpr int kOpenBlockToken = 3; // GUESS: opens a block
constexpr int kCloseBlockToken = 4; // GUESS: closes a block
constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry
constexpr int kSeparatorToken = 0x12; // GUESS: separates values

// Saves the unit identifier unless it is -1, then the list of armies if there are any.
// Opens and closes a block around the list according to the nesting depth.
extern "C" void EU5_ABI MergeUnitsCommand_Write(CMergeUnitsCommand* command, MergeContext* context) // GUESS: saves the object
{
    if (command->unitId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnitToken);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, command->unitId);
        Serializer_WriteToken(context, kEndEntryToken);
    }

    int unitCount = command->unitCount;
    if (unitCount <= 0) {
        return;
    }

    int* unitIds = command->unitIds;
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kArmiesToken);
    Serializer_WriteToken(context, kAssignToken);

    if (context->batchDepth >= 0) {
        Serializer_WriteToken(context, kOpenBlockToken);
        Serializer_WriteToken(context, kSeparatorToken);
    }
    ++context->batchDepth;

    for (int i = 0; i < unitCount; ++i) {
        Serializer_WriteUInt32(context, unitIds[i]);
        Serializer_WriteToken(context, kSeparatorToken);
    }

    int oldDepth = context->batchDepth;
    context->batchDepth = oldDepth - 1;
    if (oldDepth <= 0) {
        return;
    }

    Serializer_WriteToken(context, kCloseBlockToken);
    return Serializer_WriteToken(context, kEndEntryToken);
}
