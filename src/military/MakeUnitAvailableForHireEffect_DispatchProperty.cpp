#include "MakeUnitAvailableForHireEffect_DispatchProperty.h"

// Dispatches a 32-bit key to the corresponding subobject handler for keys 0x515 and 0x3277.
// For any other key, queries the effect's vtable fallback slot and forwards the result to the fallback handler.
extern "C" EU5_ABI void MakeUnitAvailableForHireEffect_DispatchProperty( // GUESS: dispatches a property key to a member handler or fallback
    CMakeUnitAvailableForHireEffect* effect,
    EffectContext* context,
    unsigned int key) {
    switch (key) {
        case kUnknownKey515:
            ParseNumericField(&effect->member100, context, 0u);
            return;
        case kUnknownKey3277:
            HandleMember40(&effect->member40, context, 0u);
            return;
        default: {
            const unsigned int fallbackValue = effect->vtable->getFallbackValue(effect, context, key);
            HandleFallbackProperty(effect, context, key, fallbackValue);
            return;
        }
    }
}
