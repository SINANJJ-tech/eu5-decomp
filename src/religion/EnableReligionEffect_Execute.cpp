#include "EnableReligionEffect_Execute.h"

// Resolves the religion from the current scope and evaluates the effect's enable flag.
// If the religion is invalid, formats and reports an error message.
// If the religion is valid, updates its enabled state, marks two global state channels dirty, and runs the post-enable callback when the low byte of the flag is nonzero.
extern "C" EU5_ABI void EnableReligionEffect_Execute(
    CEnableReligionEffect* self,
    EffectContext* context) { // GUESS: executes enable-religion script effect
    constexpr u16 kReligionScopeTag = 0x13u;
    constexpr u32 kInvalidReligionId = 0xFFFFFFFFu;
    constexpr u32 kErrorBufferCapacity = 0x200u;
    constexpr i32 kMaxFormattedLength = 0x1FF;
    constexpr u32 kUnknownDirtyChannelA = 0x1Fu;
    constexpr u32 kUnknownDirtyChannelB = 0x10u;
    constexpr u32 kDirtyFlagSet = 1u;

    const ScopeObject* scope = context->scope;
    u32 religionId = kInvalidReligionId;
    if (scope->typeTag == kReligionScopeTag) {
        religionId = scope->objectId;
    }

    Religion* religion = Religion_ResolveById(&religionId);
    u32 enableFlag = EvaluateSubsidisedFlag(
        self->valueExpr,
        context,
        context->extraContext,
        self->sourceInfo);

    if (!religion->vtable->isValid(religion)) {
        FixedString512 errorBuffer;
        errorBuffer.length = 0;

        i32 formattedLen = FormatString(
            errorBuffer.text,
            kErrorBufferCapacity,
            kInvalidScopeFormat,
            kScopeLabel);
        errorBuffer.length = (formattedLen < kMaxFormattedLength) ? formattedLen : kMaxFormattedLength;

        StringView message;
        message.data = errorBuffer.text;
        message.length = MeasureString(errorBuffer.text);
        message.flag = 0;
        ReportEffectError(self, &message);
    }

    if (religion->vtable->isValid(religion)) {
        EnableReligion(religion, enableFlag);

        MarkGlobalDirty(gGameState, kUnknownDirtyChannelA, kDirtyFlagSet);
        MarkGlobalDirty(gGameState, kUnknownDirtyChannelB, kDirtyFlagSet);

        if ((enableFlag & 0xFFu) != 0u) {
            OnReligionEnabled(religion);
        }
    }
}
