#include "DismissReligiousFigureCommand_Serialize.h"

constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
constexpr unsigned int kReligiousFigureToken = 0x3809u; // "religious_figure" in the game's token table

// Saves the country identifier and the religious figure identifier, each only if it is not -1.
extern "C" EU5_ABI void DismissReligiousFigureCommand_Serialize(CDismissReligiousFigureCommand* command, Serializer* serializer) // GUESS: saves the object
{
    if (command->countryId != kInvalidId) {
        Serializer_BeginField(serializer);
        Serializer_WriteToken(serializer, kCountryToken);
        Serializer_WriteToken(serializer, kAssignToken);
        Serializer_WriteUInt32(serializer, command->countryId);
        Serializer_WriteToken(serializer, kEndEntryToken);
    }

    if (command->religiousFigureId != kInvalidId) {
        Serializer_BeginField(serializer);
        Serializer_WriteToken(serializer, kReligiousFigureToken);
        Serializer_WriteToken(serializer, kAssignToken);
        Serializer_WriteUInt32(serializer, command->religiousFigureId);
        return Serializer_WriteToken(serializer, kEndEntryToken);
    }
}
