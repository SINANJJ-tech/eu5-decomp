#include "PeaceTreatyInstallRuler_Serialize.h"

// Serializes the ruler ID when it is not -1.
// If the enabled flag is non-zero, also serializes the ruler type.
extern "C" EU5_ABI void PeaceTreatyInstallRuler_Serialize(CPeaceTreatyInstallRuler* self, void* writer)
{
    constexpr int kInvalidId = -1;
    constexpr int kUnknownRulerIdToken = 0x2CD7;
    constexpr int kUnknownRulerTypeToken = 0x367C;
    constexpr int kAssignToken = 1;
    constexpr int kEndEntryToken = 0x10;

    if (self->rulerId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownRulerIdToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->rulerId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->enabled == 0) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownRulerTypeToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->rulerType);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
