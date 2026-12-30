#include "PeaceTreatyWithProvince_Serialize.h"

constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kProvinceToken = 0x27D2u; // "province" in the game's token table
constexpr unsigned int kOverrideActualTakerToken = 0x367Cu; // "override_actual_taker" in the game's token table

// Saves the overriding taker and the province identifier when they are set.
// The taker is written if bit 0 of stateFlags is set on entry, and again if stateFlags
// is 1 after the province.
extern "C" EU5_ABI void PeaceTreatyWithProvince_Serialize(CPeaceTreatyWithProvince* self, void* context) // GUESS: saves the object
{
    int initialTakerId = self->overrideActualTakerId;
    unsigned char initialStateFlags = self->stateFlags;

    if (initialTakerId != kInvalidId && (initialStateFlags & 1) != 0) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kOverrideActualTakerToken);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<unsigned int>(initialTakerId));
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->provinceId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kProvinceToken);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<unsigned int>(self->provinceId));
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->stateFlags == 1) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kOverrideActualTakerToken);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<unsigned int>(self->overrideActualTakerId));
        return Serializer_WriteToken(context, kEndEntryToken);
    }

    return;
}
