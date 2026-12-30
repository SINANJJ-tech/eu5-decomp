#include "SetAutobalanceArmyCommand_Serialize.h"

// Serializes the autobalance flag byte and, if the army identifier is not 0xFFFFFFFF, also serializes the army identifier.
// Returns the result of the last stream token write performed.
extern "C" EU5_ABI unsigned long long SetAutobalanceArmyCommand_Serialize(CSetAutobalanceArmyCommand* self, SerializeStream* stream) // GUESS: serializes set autobalance army command fields
{
    constexpr unsigned int kInvalidArmyId = 0xFFFFFFFFu;
    constexpr unsigned int kUnknownToken2D2 = 0x2D2u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken27F7 = 0x27F7u; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnknownToken2D2);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteFlag(stream, self->autobalanceFlag);
    unsigned long long result = Serializer_WriteToken(stream, kEndEntryToken);
    if (self->armyId == kInvalidArmyId) {
        return result;
    }

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnknownToken27F7);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->armyId);
    return Serializer_WriteToken(stream, kEndEntryToken);
}
