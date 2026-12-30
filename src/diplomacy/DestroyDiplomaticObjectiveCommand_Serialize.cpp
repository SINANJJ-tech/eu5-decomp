#include "DestroyDiplomaticObjectiveCommand_Serialize.h"

// Saves the objective identifier.
// When hasIdentity is 1, also saves the identity. Returns the result of the last write.
extern "C" EU5_ABI unsigned long long DestroyDiplomaticObjectiveCommand_Serialize(CDestroyDiplomaticObjectiveCommand* self, void* writer) // GUESS: saves the object
{
    constexpr unsigned int kDiplomaticObjectivesToken = 0x32B0u; // "diplomatic_objectives" in the game's token table
    constexpr unsigned int kIdentityToken = 0xDBu; // "identity" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kDiplomaticObjectivesToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->objectiveId);
    unsigned long long result = Serializer_WriteToken(writer, kEndEntryToken);

    if (self->hasIdentity == 1) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kIdentityToken);
        Serializer_WriteToken(writer, kAssignToken);
        Writer_WritePointer(writer, self->identity);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }

    return result;
}
