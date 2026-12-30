#include "SetCabinetCharacterCommand_Serialize.h"

// Serializes the primary character, secondary character, and enabled flag fields when set.
// Each character identifier is written only if it is not -1, and the enabled value is written only if non-zero.
extern "C" void EU5_ABI SetCabinetCharacterCommand_Serialize(CSetCabinetCharacterCommand* self, void* writer) // GUESS: serializes cabinet character command fields
{
    constexpr int kInvalidCharacterId = -1;
    constexpr int kUnknownToken2CD7 = 0x2CD7; // GUESS: serializer token
    constexpr int kSecondaryCharacterToken = 0x2DF2; // GUESS: serializer token
    constexpr int kUnknownToken20C = 0x20C; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->primaryCharacter != kInvalidCharacterId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken2CD7);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->primaryCharacter);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->secondaryCharacter != kInvalidCharacterId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kSecondaryCharacterToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->secondaryCharacter);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->characterEnabled != 0) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken20C);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteCount(writer, self->characterEnabled);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
