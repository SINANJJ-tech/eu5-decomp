#include "ExtendRegencyCommand_Serialize.h"

// Saves the country identifier unless it is -1.
extern "C" EU5_ABI void ExtendRegencyCommand_Serialize(CExtendRegencyCommand* self, void* context) { // GUESS: saves the object
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kCountryToken = 0x2CD7; // "country" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->countryId == kInvalidId) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kCountryToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->countryId);
    return Serializer_WriteToken(context, kEndEntryToken);
}
