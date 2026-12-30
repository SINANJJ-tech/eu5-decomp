#include "ToggleAutoReturnHomeAtWarCommand_Serialize.h"

// Writes the target identifier entry to the writer when targetId is not -1.
// Returns immediately without writing anything if targetId is -1.
extern "C" EU5_ABI void ToggleAutoReturnHomeAtWarCommand_Serialize(CToggleAutoReturnHomeAtWarCommand* command, CommandWriter* writer) // GUESS: serializes toggle auto return home command
{
    constexpr int kInvalidId = -1;
    constexpr unsigned int kUnknownToken27F7 = 0x27F7u; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (command->targetId == kInvalidId)
    {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken27F7);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->targetId);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
