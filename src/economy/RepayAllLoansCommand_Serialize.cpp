#include "RepayAllLoansCommand_Serialize.h"

constexpr int kInvalidId = -1;
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table

// Serializes the command's country identifier into the given context if it is
// not -1. Does nothing when the country identifier is -1.
extern "C" EU5_ABI void RepayAllLoansCommand_Serialize(CRepayAllLoansCommand* self, GameContext* context) // GUESS: serializes the repay all loans command
{
    if (self->countryId == kInvalidId) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kCountryToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, self->countryId);
    return Serializer_WriteToken(context, kEndEntryToken);
}
