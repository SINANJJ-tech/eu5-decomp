#include "AIParliamentTarget_Serialize.h"

// When stateFlag is 0, writes the stateFlag entry to the writer context, re-reading stateFlag after the header tokens.
// When hasTargetRef equals 1, writes the targetRef field by address under its key identifier.
extern "C" EU5_ABI void AIParliamentTarget_Serialize(CAIParliamentTarget* self, void* writer) // GUESS: serializes parliament target state and reference
{
    constexpr unsigned int kStateFlagKey = 0x2817u; // GUESS: key identifier for stateFlag
    constexpr unsigned int kTargetRefKey = 0x38D8u; // GUESS: key identifier for targetRef
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->stateFlag == 0) {
        Serializer_BeginField(writer, writer);
        Serializer_WriteToken(writer, kStateFlagKey);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteFlag(writer, static_cast<unsigned int>(self->stateFlag));
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->hasTargetRef == 1) {
        return Writer_WriteTargetField(writer, kTargetRefKey, &self->targetRef);
    }
}
