#include "RefreshDiplomaticObjectiveCommand_Serialize.h"

// Saves the objective identifier unless it is 0xFFFFFFFF, and the 64-bit identity unless it is zero.
extern "C" EU5_ABI void RefreshDiplomaticObjectiveCommand_Serialize(CRefreshDiplomaticObjectiveCommand* self, SerializeStream* stream) // GUESS: saves the object
{
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu; // GUESS: marks an unset identifier
    constexpr unsigned int kDiplomaticObjectivesToken = 0x32B0u; // "diplomatic_objectives" in the game's token table
    constexpr unsigned int kIdentityToken = 0xDBu; // "identity" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->objectiveId != kInvalidId) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kDiplomaticObjectivesToken);
        Serializer_WriteToken(stream, kAssignToken);
        unsigned int objectiveValue = self->objectiveId;
        Serializer_WriteUInt32(stream, objectiveValue);
        Serializer_WriteToken(stream, kEndEntryToken);
    }

    if (self->identity != 0) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kIdentityToken);
        Serializer_WriteToken(stream, kAssignToken);
        unsigned long long identityValue = self->identity;
        Writer_WritePointer(stream, identityValue);
        return Serializer_WriteToken(stream, kEndEntryToken);
    }

    return;
}
