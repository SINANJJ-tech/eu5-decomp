#include "SetAutobalanceArmyCommand_Serialize.h"

// Saves the new setting and, unless it is 0xFFFFFFFF, the unit identifier.
// Returns the result of the last token write.
extern "C" EU5_ABI unsigned long long SetAutobalanceArmyCommand_Serialize(CSetAutobalanceArmyCommand* self, SerializeStream* stream) // GUESS: saves the object
{
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu; // GUESS: marks an unset identifier
    constexpr unsigned int kValueToken = 0x2D2u; // "value" in the game's token table
    constexpr unsigned int kUnitToken = 0x27F7u; // "unit" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kValueToken);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteFlag(stream, self->value);
    unsigned long long result = Serializer_WriteToken(stream, kEndEntryToken);
    if (self->unitId == kInvalidId) {
        return result;
    }

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnitToken);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->unitId);
    return Serializer_WriteToken(stream, kEndEntryToken);
}
