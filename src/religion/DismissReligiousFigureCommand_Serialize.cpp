#include "DismissReligiousFigureCommand_Serialize.h"

constexpr int kInvalidId = -1;
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: serializer token
constexpr unsigned int kTokenTargetId = 0x3809u; // GUESS: serializer token

// Serializes the command's figure identifier and target identifier into the
// serializer when each field is not -1.
extern "C" EU5_ABI void DismissReligiousFigureCommand_Serialize(CDismissReligiousFigureCommand* command, Serializer* serializer) // GUESS: serializes the dismiss religious figure command
{
    if (command->figureId != kInvalidId) {
        Serializer_BeginField(serializer);
        Serializer_WriteToken(serializer, kUnknownToken2CD7);
        Serializer_WriteToken(serializer, kAssignToken);
        Serializer_WriteUInt32(serializer, command->figureId);
        Serializer_WriteToken(serializer, kEndEntryToken);
    }

    if (command->targetId != kInvalidId) {
        Serializer_BeginField(serializer);
        Serializer_WriteToken(serializer, kTokenTargetId);
        Serializer_WriteToken(serializer, kAssignToken);
        Serializer_WriteUInt32(serializer, command->targetId);
        return Serializer_WriteToken(serializer, kEndEntryToken);
    }
}
