#pragma once
#include "../common/abi.h"

struct CRepayAllPossibleLoansCommand {
    char pad_00[0x20];
    int countryId; // +0x20 // GUESS: country identifier, -1 when unset
    char pad_24[4];
    int* loanIds;  // +0x28 GUESS: pointer to loan ID array
    char pad_30[4];
    int loanCount; // +0x34 GUESS: number of loan IDs
};

struct SerializerContext { // GUESS: text or token serializer state
    char pad_00[0x18];
    int nestingDepth; // +0x18 GUESS: block nesting depth counter
};

enum SerializerToken : int { // GUESS: serializer control and field key tokens
    kInvalidId = -1,            // GUESS: marks an unset identifier
    kAssignToken = 1,               // GUESS: field assignment token
    kOpenBlockToken = 3,            // GUESS: begin block token
    kCloseBlockToken = 4,           // GUESS: end block token
    kEndEntryToken = 0x10,          // GUESS: end field token
    kSeparatorToken = 0x12,         // GUESS: element separator token
    kCountryToken = 0x2CD7, // "country" in the game's token table
    kRepayableLoansToken = 0x37EB, // "repayable_loans" in the game's token table
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerContext* context);            // GUESS: starts a new serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerContext* context, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerContext* context, int value);   // GUESS: writes a 32-bit value

extern "C" EU5_ABI void RepayAllPossibleLoansCommand_Serialize(
    CRepayAllPossibleLoansCommand* self,
    SerializerContext* context); // GUESS: serializes the repay mode and loan ID list
