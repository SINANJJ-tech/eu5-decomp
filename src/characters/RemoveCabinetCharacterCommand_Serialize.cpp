#include "RemoveCabinetCharacterCommand_Serialize.h"

// Saves the country identifier unless it is -1, and the cabinet index unless it is 0.
extern "C" EU5_ABI void RemoveCabinetCharacterCommand_Serialize(CRemoveCabinetCharacterCommand* self, CommandWriter* writer) { // GUESS: saves the object
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
    constexpr unsigned int kIndexToken = 0x20Cu; // "index" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->countryId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kCountryToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->countryId);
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
