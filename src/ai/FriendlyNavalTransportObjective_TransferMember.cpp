#include "FriendlyNavalTransportObjective_TransferMember.h"

// Matches a 32-bit member token against known fields on the objective and passes the selected field to its transfer helper.
// Returns true if the token matched a known member, or false otherwise.
extern "C" EU5_ABI bool FriendlyNavalTransportObjective_TransferMember( // GUESS: dispatches a member token to its stream transfer helper
    CFriendlyNavalTransportObjective* objective,
    StreamContext* context,
    unsigned int memberToken) {
    switch (memberToken) {
        case kUnknownToken354E:
            TransferU16Member(context, &objective->member354E);
            return true;
        case kUnknownToken354F:
            TransferU16Member(context, &objective->member354F);
            return true;
        case kUnknownToken3E34:
            TransferMember3E34(context, &objective->member3E34);
            return true;
        default:
            return false;
    }
}
