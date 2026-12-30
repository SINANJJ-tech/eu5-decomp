#include "ChangeReligionEffect_Execute.h"

// Resolves the subject entity from the current scope and evaluates the target religion scope.
// If the resolved religion is valid, enables it, applies the religion change to the subject, and sends the change notification.
// Otherwise formats and reports an error message for the invalid target.
extern "C" EU5_ABI void ChangeReligionEffect_Execute(
    CChangeReligionEffect* self,
    ScopeContext* scope) { // GUESS: executes change-religion script effect
    constexpr u16 kSubjectScopeTag = 0x08u;
    constexpr u16 kReligionScopeTag = 0x13u;
    constexpr u32 kInvalidObjectId = 0xFFFFFFFFu;
    constexpr u32 kMessageBufferCapacity = 0x200u;
    constexpr i32 kMaxMessageLength = 0x1FF;

    const ScopeObject* current = scope->currentScope;
    ObjectHandle subjectHandle{
        (current->typeTag == kSubjectScopeTag) ? current->objectId : kInvalidObjectId
    };
    SubjectEntity* subject = Country_ResolveById2(&subjectHandle);

    ScopeObject targetScope;
    ScopeExpression_Evaluate(
        &self->targetEvaluator,
        &targetScope,
        scope,
        &self->sourceLocation,
        0u,
        0u);

    ObjectHandle religionHandle{
        (targetScope.typeTag == kReligionScopeTag) ? targetScope.objectId : kInvalidObjectId
    };
    ReligionObject* religion = Religion_ResolveById(&religionHandle);

    if (religion->vtable->isValid(religion)) {
        EnableReligion(religion, true);
        ApplyReligionChange(subject, religion, true);
        NotifyReligionChanged(subject, religion);
        return;
    }

    FixedMessageBuffer messageBuffer;
    messageBuffer.length = 0;
    i32 written = FormatString(
        messageBuffer.data,
        kMessageBufferCapacity,
        kInvalidScopeFormat,
        kTargetLabel_ChangeReligionEffect);
    messageBuffer.length = (written < kMaxMessageLength) ? written : kMaxMessageLength;

    StringSlice errorMessage;
    errorMessage.data = messageBuffer.data;
    errorMessage.length = static_cast<u32>(MeasureString(messageBuffer.data));
    errorMessage.ownsBuffer = 0u;
    ReportEffectError(self, &errorMessage);
}
