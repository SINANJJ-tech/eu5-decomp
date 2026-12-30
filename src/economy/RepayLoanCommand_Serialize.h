#pragma once
#include "../common/abi.h"

struct CRepayLoanCommand {
    char pad00[0x20];
    int countryId; // +0x20 // GUESS: country identifier
    int loanId; // +0x24 // GUESS: loan identifier
};

static_assert(__builtin_offsetof(CRepayLoanCommand, countryId) == 0x20, "countryId offset");
static_assert(__builtin_offsetof(CRepayLoanCommand, loanId) == 0x24, "loanId offset");

extern "C" EU5_ABI void Serializer_BeginField(void* stream); // GUESS: starts a serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(void* stream, unsigned int token); // GUESS: writes a token or delimiter to the stream
extern "C" EU5_ABI void Serializer_WriteUInt32(void* stream, unsigned int value); // GUESS: writes a 32-bit unsigned integer value

extern "C" EU5_ABI void RepayLoanCommand_Serialize(CRepayLoanCommand* command, void* stream); // GUESS: serializes repay loan command fields
