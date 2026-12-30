#include "PeaceTreatyWithProvince_Serialize.h"

constexpr int kInvalidId = -1;
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kUnknownToken27D2 = 0x27D2u; // GUESS: serializer token
constexpr unsigned int kUnknownToken367C = 0x367Cu; // GUESS: serializer token

// Serializes the treaty's primary identifier and province identifier into the
// given context when they are present and active. The primary identifier is
// emitted if bit 0 of stateFlags is set on entry, and again if stateFlags
// equals 1 after the province entry.
extern "C" EU5_ABI void PeaceTreatyWithProvince_Serialize(CPeaceTreatyWithProvince* self, void* context) // GUESS: serializes peace treaty province fields
{
    int initialPrimaryId = self->primaryId;
    unsigned char initialStateFlags = self->stateFlags;

    if (initialPrimaryId != kInvalidId && (initialStateFlags & 1) != 0) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken367C);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<unsigned int>(initialPrimaryId));
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->provinceId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken27D2);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<unsigned int>(self->provinceId));
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->stateFlags == 1) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken367C);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<unsigned int>(self->primaryId));
        return Serializer_WriteToken(context, kEndEntryToken);
    }

    return;
}
