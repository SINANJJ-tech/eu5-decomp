#include "RepayAllPossibleLoansCommand_Serialize.h"

// Serializes the command's repay mode when it is not -1, then serializes the loan ID array
// if the loan count is positive. Opens and closes a serializer block around the loan IDs
// according to the context's nesting depth counter.
extern "C" EU5_ABI void RepayAllPossibleLoansCommand_Serialize(
    CRepayAllPossibleLoansCommand* self,
    SerializerContext* context)
{
    if (self->repayMode != kRepayModeNone) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kUnknownToken2CD7);
        Serializer_WriteToken(context, kAssignToken);
        int mode = self->repayMode;
        Serializer_WriteUInt32(context, mode);
        Serializer_WriteToken(context, kEndEntryToken);
    }

    int count = self->loanCount;
    if (count <= 0) {
        return;
    }

    int* loanIds = self->loanIds;
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownFieldKeyLoans);
    Serializer_WriteToken(context, kAssignToken);

    int depth = context->nestingDepth;
    if (depth >= 0) {
        Serializer_WriteToken(context, kOpenBlockToken);
        Serializer_WriteToken(context, kSeparatorToken);
        depth = context->nestingDepth;
    }
    context->nestingDepth = static_cast<int>(static_cast<unsigned int>(depth) + 1u);

    int index = 0;
    while (index != count) {
        int loanId = loanIds[index];
        Serializer_WriteUInt32(context, loanId);
        Serializer_WriteToken(context, kSeparatorToken);
        ++index;
    }

    int previousDepth = context->nestingDepth;
    context->nestingDepth = static_cast<int>(static_cast<unsigned int>(previousDepth) - 1u);
    if (previousDepth <= 0) {
        return;
    }
    Serializer_WriteToken(context, kCloseBlockToken);
    return Serializer_WriteToken(context, kEndEntryToken);
}
