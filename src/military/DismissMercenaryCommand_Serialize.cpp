#include "DismissMercenaryCommand_Serialize.h"

// Saves the country identifier and the mercenary identifier, each only if it is not -1.
extern "C" EU5_ABI void DismissMercenaryCommand_Serialize(CDismissMercenaryCommand* self, SerializationContext* context) // GUESS: saves the object
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kCountryToken = 0x2CD7; // "country" in the game's token table
    constexpr int kMercenaryToken = 0x30E1; // "mercenary" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->countryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kCountryToken);
        Serializer_WriteToken(context, kAssignToken);
        int countryId = self->countryId;
        Serializer_WriteUInt32(context, countryId);
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->mercenaryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kMercenaryToken);
        Serializer_WriteToken(context, kAssignToken);
        int mercenaryId = self->mercenaryId;
        Serializer_WriteUInt32(context, mercenaryId);
        return Serializer_WriteToken(context, kEndEntryToken);
    }

    return;
}
