#include "SetUnitActivityCommand_Serialize.h"

constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
constexpr unsigned short kInvalidNestedShort = 0xFFFFu; // GUESS: sentinel for unset nested field
constexpr unsigned int kUnitToken = 0x27F7u; // "unit" in the game's token table
constexpr unsigned int kActivityToken = 0x3642u; // "activity" in the game's token table
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kOpenBlockToken = 3u; // GUESS: opens a block
constexpr unsigned int kCloseBlockToken = 4u; // GUESS: closes a block
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

// Saves the unit identifier unless it is -1.
// Unless the activity state is empty, it also opens a block, saves the activity state
// while tracking the depth, and closes the block.
extern "C" EU5_ABI void SetUnitActivityCommand_Serialize(CSetUnitActivityCommand* command, ActivityContext* activity) {
    int initialUnitId = command->unitId;
    if (initialUnitId != kInvalidId) {
        Serializer_BeginField(activity);
        Serializer_WriteToken(activity, kUnitToken);
        Serializer_WriteToken(activity, kAssignToken);
        int unitId = command->unitId;
        Serializer_WriteUInt32(activity, unitId);
        Serializer_WriteToken(activity, kEndEntryToken);
    }

    if (command->activityState.unknown_0x00 == 0 &&
        command->activityState.unknown_0x04 == kInvalidId &&
        command->activityState.unknown_0x08 == kInvalidNestedShort) {
        return;
    }

    Serializer_BeginField(activity);
    Serializer_WriteToken(activity, kActivityToken);
    Serializer_WriteToken(activity, kAssignToken);

    int depth = activity->depth;
    if (depth >= 0) {
        Serializer_WriteToken(activity, kOpenBlockToken);
        Serializer_WriteToken(activity, kEndEntryToken);
        depth = activity->depth;
    }
    depth += 1;
    activity->depth = depth;

    SerializeNestedActivityState(activity, &command->activityState);
    activity->depth -= 1;

    Serializer_BeginField(activity);

    int afterReset = activity->depth;
    if (afterReset >= 0) {
        Serializer_WriteToken(activity, kCloseBlockToken);
    }

    return Serializer_WriteToken(activity, kEndEntryToken);
}
