#include "FoundReligiousOrderEffect_Validate.h"

// Validates the type, calling, and religion parameters of the effect in sequence.
// Returns 0 immediately if either of the first two checks fails, or returns the result of the third check.
extern "C" EU5_ABI unsigned int FoundReligiousOrderEffect_Validate(CFoundReligiousOrderEffect* self) { // GUESS: validates effect parameters
    const StringSpan typeName = {
        kTypeKey,
        kTypeParamNameLength,
        0u,
        {0u, 0u, 0u}
    };
    if (static_cast<unsigned char>(BindEffectParameter(&self->typeParam, self, &typeName)) == 0u) {
        return 0u;
    }

    const StringSpan callingName = {
        kCallingParamName,
        kCallingParamNameLength,
        0u,
        {0u, 0u, 0u}
    };
    if (static_cast<unsigned char>(BindEffectParameter(&self->callingParam, self, &callingName)) == 0u) {
        return 0u;
    }

    const StringSpan religionName = {
        kReligionKey,
        kReligionParamNameLength,
        0u,
        {0u, 0u, 0u}
    };
    return BindEffectParameter(&self->religionParam, self, &religionName);
}
