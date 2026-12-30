#include "DestroyDiplomaticObjectiveCommand_Serialize.h"

// Serializes the command's objective identifier to the writer context.
// When hasTargetData equals 1, also serializes targetData and returns the final writer status.
extern "C" EU5_ABI unsigned long long DestroyDiplomaticObjectiveCommand_Serialize(CDestroyDiplomaticObjectiveCommand* self, void* writer) // GUESS: serializes command fields to writer context
{
    constexpr unsigned int kUnknownToken32B0 = 0x32B0u; // GUESS: key identifier for objectiveId
    constexpr unsigned int kUnknownTokenDB = 0xDBu; // GUESS: key identifier for targetData
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken32B0);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->objectiveId);
    unsigned long long result = Serializer_WriteToken(writer, kEndEntryToken);

    if (self->hasTargetData == 1) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownTokenDB);
        Serializer_WriteToken(writer, kAssignToken);
        Writer_WritePointer(writer, self->targetData);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }

    return result;
}
