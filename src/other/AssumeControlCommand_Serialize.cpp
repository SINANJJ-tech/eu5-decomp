#include "AssumeControlCommand_Serialize.h"

// Saves the location identifier unless it is 0xFFFF, and the country identifier unless it is -1.
extern "C" EU5_ABI void AssumeControlCommand_Serialize(CAssumeControlCommand* self, SerializationContext* context) // GUESS: saves the object
{
    constexpr unsigned short kInvalidShortId = 0xFFFFu; // GUESS: sentinel for unset 16-bit identifier
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr unsigned int kLocationToken = 0x27F6u; // "location" in the game's token table
    constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->locationId != kInvalidShortId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kLocationToken);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<int>(self->locationId));
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->countryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kCountryToken);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, self->countryId);
        return Serializer_WriteToken(context, kEndEntryToken);
    }

    return;
}
