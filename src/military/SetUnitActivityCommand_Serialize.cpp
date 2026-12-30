#include "SetUnitActivityCommand_Serialize.h"

constexpr int kInvalidActivityState = -1; // GUESS: sentinel for unset activity state
constexpr unsigned short kInvalidNestedShort = 0xFFFFu; // GUESS: sentinel for unset nested field
constexpr unsigned int kUnknownToken27F7 = 0x27F7u; // GUESS: activity state field token
constexpr unsigned int kUnknownTokenNested = 0x3642u; // GUESS: nested activity field token
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kOpenBlockToken = 3u; // GUESS: opens a block
constexpr unsigned int kCloseBlockToken = 4u; // GUESS: closes a block
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

// Writes the command's activity state field when it is not the invalid sentinel.
// Unless the nested activity state matches its empty sentinel values, it also
// opens a nested block, serializes the nested state while tracking depth, and
// closes the block.
extern "C" EU5_ABI void SetUnitActivityCommand_Serialize(CSetUnitActivityCommand* command, ActivityContext* activity) {
    int initialState = command->state;
    if (initialState != kInvalidActivityState) {
        Serializer_BeginField(activity);
        Serializer_WriteToken(activity, kUnknownToken27F7);
        Serializer_WriteToken(activity, kAssignToken);
        int currentState = command->state;
        Serializer_WriteUInt32(activity, currentState);
        Serializer_WriteToken(activity, kEndEntryToken);
    }

    if (command->nested.unknown_0x00 == 0 &&
        command->nested.unknown_0x04 == kInvalidActivityState &&
        command->nested.unknown_0x08 == kInvalidNestedShort) {
        return;
    }

    Serializer_BeginField(activity);
    Serializer_WriteToken(activity, kUnknownTokenNested);
    Serializer_WriteToken(activity, kAssignToken);

    int depth = activity->depth;
    if (depth >= 0) {
        Serializer_WriteToken(activity, kOpenBlockToken);
        Serializer_WriteToken(activity, kEndEntryToken);
        depth = activity->depth;
    }
    depth += 1;
    activity->depth = depth;

    SerializeNestedActivityState(activity, &command->nested);
    activity->depth -= 1;

    Serializer_BeginField(activity);

    int afterReset = activity->depth;
    if (afterReset >= 0) {
        Serializer_WriteToken(activity, kCloseBlockToken);
    }

    return Serializer_WriteToken(activity, kEndEntryToken);
}
