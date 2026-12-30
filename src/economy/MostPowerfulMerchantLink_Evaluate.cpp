#include "MostPowerfulMerchantLink_Evaluate.h"

// Initializes the output result to zero, looks up the market from the input
// scope descriptor, and checks whether the market is valid and has at least one
// merchant. If so, it resolves the first merchant's owner and writes the owner
// identifier and scope tag into the result before returning the result pointer.
extern "C" EU5_ABI unsigned long long MostPowerfulMerchantLink_Evaluate(CMostPowerfulMerchantLink*, LinkResult* result, ScopeDescriptor** descriptorHolder)
{
    constexpr unsigned short kMarketScopeTag = 0x15u;
    constexpr unsigned short kOwnerScopeTag = 8u;
    constexpr int kInvalidMarketId = -1;
    constexpr unsigned int kMerchantEntryDataOffset = 0x10u;

    result->code.full = 0;
    result->value = 0;

    ScopeDescriptor* descriptor = *descriptorHolder;
    int marketId;
    if (descriptor->tag == kMarketScopeTag) {
        marketId = static_cast<int>(descriptor->value);
    } else {
        marketId = kInvalidMarketId;
    }

    MerchantMarket* market = LookupMerchantMarket(&marketId);

    if (market->vtable->isValid(market)) {
        if (market->merchantCount != 0) {
            char* firstEntry = *market->merchantList;
            void* entryData = firstEntry + kMerchantEntryDataOffset;

            MerchantCountry* ownerInfo = Country_ResolveById(entryData);

            result->code.tag = kOwnerScopeTag;
            unsigned int ownerId = ownerInfo->ownerId;
            result->value = static_cast<unsigned long long>(ownerId);
        }
    }

    return reinterpret_cast<unsigned long long>(result);
}
