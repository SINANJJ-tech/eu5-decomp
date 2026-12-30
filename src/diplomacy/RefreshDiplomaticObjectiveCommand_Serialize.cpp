#include "RefreshDiplomaticObjectiveCommand_Serialize.h"

// Serializes the command's 32-bit objective identifier if it is not 0xFFFFFFFF.
// Then serializes the 64-bit target identifier if it is non-zero.
extern "C" EU5_ABI void RefreshDiplomaticObjectiveCommand_Serialize(CRefreshDiplomaticObjectiveCommand* self, SerializeStream* stream) // GUESS: serializes refresh diplomatic objective command fields
{
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu;
    constexpr unsigned int kUnknownToken32B0 = 0x32B0u; // GUESS: serializer token
    constexpr unsigned int kUnknownTokenDB = 0xDBu; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->objectiveId != kInvalidId) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kUnknownToken32B0);
        Serializer_WriteToken(stream, kAssignToken);
        unsigned int objectiveValue = self->objectiveId;
        Serializer_WriteUInt32(stream, objectiveValue);
        Serializer_WriteToken(stream, kEndEntryToken);
    }

    if (self->targetId != 0) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kUnknownTokenDB);
        Serializer_WriteToken(stream, kAssignToken);
        unsigned long long targetValue = self->targetId;
        Writer_WritePointer(stream, targetValue);
        return Serializer_WriteToken(stream, kEndEntryToken);
    }

    return;
}
