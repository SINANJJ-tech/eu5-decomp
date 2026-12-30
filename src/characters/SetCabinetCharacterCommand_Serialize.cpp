#include "SetCabinetCharacterCommand_Serialize.h"

// Saves the country and character identifiers unless they are -1, and the cabinet index unless it is 0.
extern "C" void EU5_ABI SetCabinetCharacterCommand_Serialize(CSetCabinetCharacterCommand* self, void* writer) // GUESS: saves the object
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kCountryToken = 0x2CD7; // "country" in the game's token table
    constexpr int kCharToken = 0x2DF2; // "char" in the game's token table
    constexpr int kIndexToken = 0x20C; // "index" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->countryId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kCountryToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->countryId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->characterId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kCharToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->characterId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->cabinetIndex != 0) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kIndexToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteCount(writer, self->cabinetIndex);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
