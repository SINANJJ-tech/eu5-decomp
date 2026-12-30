#include "PeaceTreatyInstallRuler_Serialize.h"

// Saves the country identifier unless it is -1.
// When hasOverride is nonzero, also saves the overriding taker.
extern "C" EU5_ABI void PeaceTreatyInstallRuler_Serialize(CPeaceTreatyInstallRuler* self, void* writer)
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kCountryToken = 0x2CD7; // "country" in the game's token table
    constexpr int kOverrideActualTakerToken = 0x367C; // "override_actual_taker" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->countryId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kCountryToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->countryId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->hasOverride == 0) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kOverrideActualTakerToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->overrideActualTakerId);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
