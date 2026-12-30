#include "PatrolTheSeasObjective_Serialize.h"

// Returns immediately when the flag at offset 0x24 is zero.
// Otherwise begins a serialized entry, writes the payload field and assignment tokens,
// serializes the inline payload at offset 0x10, and closes the entry with the end marker.
extern "C" EU5_ABI void PatrolTheSeasObjective_Serialize(CPatrolTheSeasObjective* self, void* context) // GUESS: serializes patrol-the-seas objective payload
{
    constexpr unsigned int kUnknownToken2DC0 = 0x2DC0; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->hasPayload == 0) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownToken2DC0);
    Serializer_WriteToken(context, kAssignToken);
    SerializerWriter_WriteInnerData(context, &self->payload);
    return Serializer_WriteToken(context, kEndEntryToken);
}
