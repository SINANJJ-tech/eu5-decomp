#include "AssumeControlCommand_Serialize.h"

// Writes targetShortId as a 32-bit integer entry when it is not 0xFFFF.
// Then writes targetId as an integer entry when it is not -1.
extern "C" EU5_ABI void AssumeControlCommand_Serialize(CAssumeControlCommand* self, SerializationContext* context) // GUESS: serializes set command identifiers to writer context
{
    constexpr unsigned short kInvalidShortId = 0xFFFFu; // GUESS: sentinel for unset 16-bit identifier
    constexpr int kInvalidId = -1; // GUESS: sentinel for unset 32-bit identifier
    constexpr unsigned int kUnknownToken27F6 = 0x27F6u; // GUESS: key identifier for targetShortId
    constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: key identifier for targetId
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->targetShortId != kInvalidShortId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken27F6);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, static_cast<int>(self->targetShortId));
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (self->targetId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken2CD7);
        Serializer_WriteToken(context, kAssignToken);
        Serializer_WriteUInt32(context, self->targetId);
        return Serializer_WriteToken(context, kEndEntryToken);
    }

    return;
}
