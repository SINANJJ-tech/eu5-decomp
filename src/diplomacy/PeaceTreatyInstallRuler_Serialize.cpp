#include "PeaceTreatyInstallRuler_Serialize.h"

// Serializes the ruler ID when it is not -1.
// If the enabled flag is non-zero, also serializes the ruler type.
extern "C" EU5_ABI void PeaceTreatyInstallRuler_Serialize(CPeaceTreatyInstallRuler* self, void* writer)
{
    constexpr int kInvalidId = -1;
    constexpr int kUnknownToken2CD7 = 0x2CD7; // GUESS: serializer token
    constexpr int kUnknownToken367C = 0x367C; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->rulerId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken2CD7);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->rulerId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->enabled == 0) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken367C);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->rulerType);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
