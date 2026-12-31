#include "SetNeedsReformEffect_Execute.h"

// Resolves the religion from the effect parameters and evaluates the new reform flag value.
// If the target fails its first validity check, formats and reports an effect error.
// Re-checks target validity and, if valid, writes the evaluated flag byte to the target.
extern "C" EU5_ABI void SetNeedsReformEffect_Execute(
    CSetNeedsReformEffect* self,
    EffectParams* params) // GUESS: evaluates and applies needs-reform flag
{
    ErrorReportFrame frame;

    EffectDescription* description = params->description;
    int initialValue = kInvalidReligionId;
    if (description->kind == kReformTargetScopeKind) {
        initialValue = description->value;
    }
    *reinterpret_cast<int*>(frame.buffer) = initialValue;

    Religion* target = static_cast<Religion*>(Religion_ResolveById(frame.buffer));

    int reformFlag = EvaluateSubsidisedFlag(
        static_cast<void*>(&self->valueExpression),
        static_cast<void*>(params),
        params->evalContext,
        static_cast<void*>(&self->scopeData));

    unsigned char firstCheck = target->vtable->isValid(target);

    if (firstCheck == 0) {
        frame.clampedLength = 0;

        int formatResult = FormatString(
            frame.buffer,
            kErrorBufferCapacity,
            kInvalidScopeFormat,
            kScopeLabel);
        frame.clampedLength = (formatResult < kErrorBufferMaxLength) ? formatResult : kErrorBufferMaxLength;

        frame.bufferPtr = frame.buffer;

        frame.messageLength = MeasureString(
            frame.buffer,
            kErrorBufferCapacity,
            kInvalidScopeFormat,
            kScopeLabel,
            frame.buffer);

        frame.ownedFlag = 0;

        ReportEffectError(self, &frame);
    }

    const ReformTargetVTable* vtable = target->vtable;
    unsigned char secondCheck = vtable->isValid(target);
    if (secondCheck != 0) {
        target->needsReform = static_cast<unsigned char>(reformFlag);
    }
}
