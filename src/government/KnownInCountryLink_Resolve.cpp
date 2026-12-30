#include "KnownInCountryLink_Resolve.h"

// Extracts a country identifier from the link's tagged entry, looks up the corresponding country base record, and resolves the node's 64-bit key against a sub-object at offset 0x4D0.
// Writes the resolved value and result metadata into the output record and returns the output pointer as an unsigned 64-bit integer.
extern "C" EU5_ABI unsigned long long KnownInCountryLink_Resolve(CKnownInCountryLink* self, CountryLinkResult* out, CountryLink* link) // GUESS: resolves known-in-country link into output record
{
    (void)self;

    CountryCodeEntry* entry = link->entry;
    LinkQuery query;
    if (entry->code == kCountryCodeTag) {
        query.number = entry->number;
    } else {
        query.number = kInvalidCountryNumber;
    }
    unsigned char* base = Country_ResolveById(&query);

    CountryNode* node = link->node;
    unsigned long long value = node->value;
    out->state = 0;

    unsigned long long* resolved = ResolveKnownInCountry(base + kCountrySubObjectOffset, value);
    unsigned long long result = *resolved;

    out->type = kResolvedLinkType;
    out->value = result;
    return reinterpret_cast<unsigned long long>(out);
}
