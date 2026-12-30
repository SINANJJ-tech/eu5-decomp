#include "RemoveCabinetCharacterCommand_Serialize.h"

// Writes a tagged entry for the character identifier if it is not -1.
// Then writes a tagged entry for the cabinet identifier if it is non-zero.
extern "C" EU5_ABI void RemoveCabinetCharacterCommand_Serialize(CRemoveCabinetCharacterCommand* self, CommandWriter* writer) { // GUESS: serializes present character and cabinet identifiers
    constexpr int kAbsentCharacterId = -1; // GUESS: sentinel for missing character identifier
    constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: tag identifying character field
    constexpr unsigned int kUnknownToken20C = 0x20Cu; // GUESS: tag identifying cabinet field
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->characterId != kAbsentCharacterId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken2CD7);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->characterId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->cabinetId != 0) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken20C);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteCount(writer, self->cabinetId);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
