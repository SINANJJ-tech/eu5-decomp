#include "AddRivalEffect_Execute.h"

// Extracts a country ID from the referenced tagged value and resolves the first country object.
// Depending on the effect's override flag, either evaluates the target scope or re-reads the referenced tagged value to resolve the second country object.
// Calls the rival-addition helper on the first country's diplomacy subobject with the second country and returns its result.
extern "C" EU5_ABI unsigned long long AddRivalEffect_Execute(
    CAddRivalEffect* self,
    TaggedValue** valueRef) // GUESS: resolves both countries and adds rival
{
    StackLookupBlock lookup;

    TaggedValue* src = valueRef[0];
    unsigned int extracted = (src->view.tag == kCountryScopeTag) ? src->value : kInvalidCountryId;
    lookup.taggedValue.view.tagDword = extracted;

    unsigned long long first = Country_ResolveById2(&lookup.taggedValue);

    unsigned long long second;
    if (self->hasTargetOverride != 0) {
        ScopeExpression_Evaluate(
            static_cast<void*>(self->targetScope),
            &lookup.taggedValue,
            valueRef,
            static_cast<void*>(self->sourceScope),
            0,
            0);
        unsigned int extractedTarget =
            (lookup.taggedValue.view.tag == kCountryScopeTag) ? lookup.taggedValue.value : kInvalidCountryId;
        lookup.fallbackCode = extractedTarget;
        second = Country_ResolveById2(&lookup);
    } else {
        TaggedValue* srcAgain = valueRef[0];
        unsigned int extractedAgain =
            (srcAgain->view.tag == kCountryScopeTag) ? srcAgain->value : kInvalidCountryId;
        lookup.taggedValue.view.tagDword = extractedAgain;
        second = Country_ResolveById2(&lookup.taggedValue);
    }

    return AddRivalToCountry(reinterpret_cast<void*>(first + kDiplomacyDataOffset), second);
}
