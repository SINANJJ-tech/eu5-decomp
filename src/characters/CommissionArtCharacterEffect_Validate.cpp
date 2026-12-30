#include "CommissionArtCharacterEffect_Validate.h"

// Fetches the type parameter string and checks whether the validator is ready.
// If the validator is not ready, marks validation as deferred and succeeds;
// otherwise resolves the type field and reports an error on failure.
extern "C" EU5_ABI u8 CommissionArtCharacterEffect_Validate(CCommissionArtCharacterEffect* self) { // GUESS: validates and resolves the type parameter
    constexpr u32 kTypeKeyLength = 4U;
    constexpr u32 kValidationErrorLength = 17U;
    constexpr u8 kShortStringHeapFlag = 0x80U;
    constexpr u8 kShortStringInlineLenMask = 0x0FU;

    ValidatorSubobject* validator = &self->validator;
    const ShortString* typeStr = SourceRef_ResolveName(&self->typeToken);

    const u8 tag = typeStr->tag;
    const char* heapData = typeStr->heapData;
    const u32 heapLength = typeStr->heapLength;

    StringView keyView;
    keyView.data = kTypeKey;
    keyView.length = kTypeKeyLength;
    keyView.flags = 0U;

    if (validator->vtable->isReadyForValidation(validator) == 0U) {
        self->deferredValidation = 1U;
        return 1U;
    }

    const bool isHeap = (tag & kShortStringHeapFlag) != 0U;
    StringView valueView;
    valueView.data = isHeap ? heapData : reinterpret_cast<const char*>(typeStr);
    valueView.length = isHeap ? heapLength : static_cast<u32>(tag & kShortStringInlineLenMask);
    valueView.flags = 0U;

    if (EffectField_Validate(validator, &keyView, &valueView, &self->resolvedType) != 0U) {
        return 1U;
    }

    StringView errorView;
    errorView.data = kValidationErrorText;
    errorView.length = kValidationErrorLength;
    errorView.flags = 0U;
    ReportEffectError(self, &errorView);
    return 0U;
}
