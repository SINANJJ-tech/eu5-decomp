#include "MergeSpecificTradesCommand_Execute.h"

// Resolves the first and second trade objects from offsets 0x20 and 0x24 and validates each via its second vtable slot, returning 0 if either fails.
// Re-resolves the second trade object twice to obtain the target trade and its country identifier at offset 0x10,
// resolves the country, and invokes the merge execution helper.
extern "C" EU5_ABI unsigned int MergeSpecificTradesCommand_Execute(CMergeSpecificTradesCommand* self, CommandParam* param) // GUESS: validates both trades and executes merge command
{
    TradeObject* sourceTrade = ResolveTradeObject(&self->sourceTradeHandle);
    if (!sourceTrade->vtable->isValid(sourceTrade)) {
        return 0;
    }

    TradeObject* checkedTarget = ResolveTradeObject(&self->targetTradeHandle);
    if (!checkedTarget->vtable->isValid(checkedTarget)) {
        return 0;
    }

    TradeObject* targetTrade = ResolveTradeObject(&self->targetTradeHandle);
    TradeObject* countryTrade = ResolveTradeObject(&self->targetTradeHandle);
    void* country = Country_ResolveById(&countryTrade->countryId);
    return ExecuteMergeTrades(country, targetTrade, param);
}
