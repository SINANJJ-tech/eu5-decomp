#include "AttachUnitCommand_Serialize.h"

// Writes the two command identifier fields to the writer when they are not -1.
// Each present field is emitted as a key-value entry terminated by an end token.
extern "C" EU5_ABI void AttachUnitCommand_Serialize(CAttachUnitCommand* command, void* writer) // GUESS: serializes attach unit command fields
{
    constexpr int kInvalidId = -1;
    constexpr unsigned int kUnitToken = 0x27F7u; // "unit" in the game's token table
    constexpr unsigned int kTargetToken = 0x6Bu; // "target" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    const int unitCheck = command->unitId;
    if (unitCheck != kInvalidId)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnitToken);
        Serializer_WriteToken(writer, kAssignToken);
        const unsigned int unitValue = static_cast<unsigned int>(command->unitId);
        Serializer_WriteUInt32(writer, unitValue);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    const int targetCheck = command->targetId;
    if (targetCheck == kInvalidId)
    {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kTargetToken);
    Serializer_WriteToken(writer, kAssignToken);
    const unsigned int targetValue = static_cast<unsigned int>(command->targetId);
    Serializer_WriteUInt32(writer, targetValue);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
