#include "RepayAllPossibleLoansCommand_Serialize.h"

// Saves the country identifier unless it is -1, then the list of repayable loans if there are any.
// Opens and closes a block around the loan identifiers according to the context's nesting depth.
extern "C" EU5_ABI void RepayAllPossibleLoansCommand_Serialize(
    CRepayAllPossibleLoansCommand* self,
    SerializerContext* context)
{
    if (self->countryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kCountryToken);
        Serializer_WriteToken(context, kAssignToken);
        int countryId = self->countryId;
        Serializer_WriteUInt32(context, countryId);
        Serializer_WriteToken(context, kEndEntryToken);
    }

    int count = self->loanCount;
    if (count <= 0) {
        return;
    }

    int* loanIds = self->loanIds;
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kRepayableLoansToken);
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
