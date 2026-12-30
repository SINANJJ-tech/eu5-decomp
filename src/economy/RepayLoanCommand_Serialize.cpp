#include "RepayLoanCommand_Serialize.h"

// Writes the command's country and loan identifiers to the stream when present.
// Each identifier is skipped if its value is -1.
extern "C" EU5_ABI void RepayLoanCommand_Serialize(CRepayLoanCommand* command, void* stream) // GUESS: serializes repay loan command fields
{
    constexpr int kInvalidId = -1;
    constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
    constexpr unsigned int kLoanToken = 0x2EBDu; // "loan" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (command->countryId != kInvalidId) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kCountryToken);
        Serializer_WriteToken(stream, kAssignToken);
        Serializer_WriteUInt32(stream, static_cast<unsigned int>(command->countryId));
        Serializer_WriteToken(stream, kEndEntryToken);
    }

    if (command->loanId != kInvalidId) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kLoanToken);
        Serializer_WriteToken(stream, kAssignToken);
        Serializer_WriteUInt32(stream, static_cast<unsigned int>(command->loanId));
        return Serializer_WriteToken(stream, kEndEntryToken);
    }
}
