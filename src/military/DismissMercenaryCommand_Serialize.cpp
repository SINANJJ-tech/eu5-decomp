#include "DismissMercenaryCommand_Serialize.h"

// Serializes each of the two mercenary identifier fields when its value is not -1.
// For each present identifier, begins an entry, writes its field and assignment tokens,
// re-reads and writes the identifier, and terminates the entry with the end marker.
extern "C" EU5_ABI void DismissMercenaryCommand_Serialize(CDismissMercenaryCommand* self, SerializationContext* context) // GUESS: serializes mercenary identifiers to context
{
    constexpr int kInvalidId = -1;
    constexpr int kUnknownToken2CD7 = 0x2CD7; // GUESS: serializer token
    constexpr int kUnknownToken30E1 = 0x30E1; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->primaryMercenaryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken2CD7);
        Serializer_WriteToken(context, kAssignToken);
        int primaryId = self->primaryMercenaryId;
        Serializer_WriteUInt32(context, primaryId);
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->secondaryMercenaryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken30E1);
        Serializer_WriteToken(context, kAssignToken);
        int secondaryId = self->secondaryMercenaryId;
        Serializer_WriteUInt32(context, secondaryId);
        return Serializer_WriteToken(context, kEndEntryToken);
    }

    return;
}
