#include "CreateNumSubUnitEffect_HandleParseKey.h"

namespace {

constexpr unsigned int kUnknownSubobjectKey = 0x45Au; // GUESS: key delegating to embedded subobject
constexpr unsigned int kUnknownTargetKey = 0x27F7u; // GUESS: key passing text view to target subobject

} // namespace

// Dispatches two recognized parse keys for the effect and ignores all other keys.
// One key delegates to an embedded subobject helper, while the other builds a string
// view from the parse context and passes it with a state value to the target subobject.
extern "C" EU5_ABI void CreateNumSubUnitEffect_HandleParseKey(
    CCreateNumSubUnitEffect* self,
    EffectParseContext* context,
    unsigned int key) { // GUESS: dispatches parsed field key
    switch (key) {
    case kUnknownSubobjectKey:
        ParseNumericField(&self->subobject, context, 0u);
        return;
    case kUnknownTargetKey: {
        TargetSubobject* target = &self->target;
        unsigned long long stateValue = context->state->value;

        unsigned int rawSize = context->textSize;
        const char* textPtr = (rawSize != 0u) ? context->textData : kEmptyString;
        unsigned int textLen = (rawSize != 0u) ? (rawSize - 1u) : 0u;

        StringView view;
        view.data = textPtr;
        view.length = textLen;
        view.flag = 0u;

        target->vtable->handleValue(target, &view, &stateValue);
        return;
    }
    default:
        return;
    }
}
