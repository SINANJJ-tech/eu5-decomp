#include "ToggleAutoReturnHomeAtWarCommand_Serialize.h"

// Saves the unit identifier unless it is -1.
extern "C" EU5_ABI void ToggleAutoReturnHomeAtWarCommand_Serialize(CToggleAutoReturnHomeAtWarCommand* command, CommandWriter* writer) // GUESS: saves the object
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr unsigned int kUnitToken = 0x27F7u; // "unit" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (command->unitId == kInvalidId)
    {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnitToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->unitId);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
