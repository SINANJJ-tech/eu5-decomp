#include "AddAcceptedCultureEffect_Execute.h"

// Resolves a country context from the current scope and evaluates the target scope to resolve a culture object.
// If the culture object is valid, checks whether it can be added as an accepted culture and applies it if allowed.
// If the culture object is invalid, formats an error message into the stack buffer and reports the effect error.
extern "C" EU5_ABI void AddAcceptedCultureEffect_Execute(
    CAddAcceptedCultureEffect* self,
    TargetCultureContext* target) // GUESS: resolves country and culture then adds accepted culture
{
    CultureEffectErrorParams params;
    int cultureId;

    int countryId = kInvalidScopeId;
    if (target->data->kind == kCountryScopeKind) {
        countryId = target->data->value;
    }
    params.bufferData.info.word.dword0 = countryId;

    void* context = Country_ResolveById2(&params.bufferData);

    ScopeExpression_Evaluate(
        static_cast<void*>(&self->targetScope),
        &params.bufferData,
        target,
        static_cast<void*>(&self->sourceScope),
        0,
        0);

    if (params.bufferData.info.word.parts.code == kCultureScopeCode) {
        cultureId = params.bufferData.info.value;
    } else {
        cultureId = kInvalidScopeId;
    }

    CultureObject* obj = ResolveCulture(&cultureId);
    bool isValid = obj->vtable->isValid(obj);

    if (isValid) {
        bool canAdd = CanAddAcceptedCulture(context, obj->id);
        if (!canAdd) {
            return;
        }
        ApplyAcceptedCulture(context, obj->id, 1);
        return;
    }

    params.formattedLength = 0;
    int formatResult = FormatString(
        params.bufferData.text,
        kErrorBufferCapacity,
        kInvalidScopeFormat,
        kErrorSubjectName);
    int length = (formatResult < kErrorBufferMaxLength) ? formatResult : kErrorBufferMaxLength;
    params.formattedLength = length;
    params.buffer = &params.bufferData;
    int messageLength = MeasureString(&params.bufferData);
    params.code = messageLength;
    params.flag = 0;
    ReportEffectError(self, &params);
}
