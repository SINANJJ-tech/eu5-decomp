#pragma once
#include "../common/abi.h"

struct CRepayAllPossibleLoansCommand {
    char pad_00[0x20];
    int repayMode; // +0x20 GUESS: repay mode or loan kind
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
    kRepayModeNone = -1,            // GUESS: sentinel indicating no repay mode is set
    kAssignToken = 1,               // GUESS: field assignment token
    kOpenBlockToken = 3,            // GUESS: begin block token
    kCloseBlockToken = 4,           // GUESS: end block token
    kEndEntryToken = 0x10,          // GUESS: end field token
    kSeparatorToken = 0x12,         // GUESS: element separator token
    kUnknownToken2CD7 = 0x2CD7,  // GUESS: field key for repay mode
    kUnknownFieldKeyLoans = 0x37EB, // GUESS: field key for loan ID list
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerContext* context);            // GUESS: starts a new serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerContext* context, int token); // GUESS: writes a serializer control or key token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerContext* context, int value);   // GUESS: writes an integer value to the serializer

extern "C" EU5_ABI void RepayAllPossibleLoansCommand_Serialize(
    CRepayAllPossibleLoansCommand* self,
    SerializerContext* context); // GUESS: serializes the repay mode and loan ID list
