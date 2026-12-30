#include "AIParliamentTarget_Serialize.h"

// Saves the active flag when it is zero.
// Saves the target value when hasTargetRef is 1.
extern "C" EU5_ABI void AIParliamentTarget_Serialize(CAIParliamentTarget* self, void* writer) // GUESS: saves the object
{
    constexpr unsigned int kActiveToken = 0x2817u; // "active" in the game's token table
    constexpr unsigned int kTargetValueToken = 0x38D8u; // "target_value" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->active == 0) {
        Serializer_BeginField(writer, writer);
        Serializer_WriteToken(writer, kActiveToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteFlag(writer, static_cast<unsigned int>(self->active));
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->hasTargetRef == 1) {
        return Writer_WriteTargetField(writer, kTargetValueToken, &self->targetValue);
    }
}
