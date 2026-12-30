#include "SetCharacterAsDesignedHeirEffect_AssignTarget.h"

// One target kind goes to a separate handler. For other kinds, the effect
// calls its virtual assignment method and logs the target name and location on failure.
extern "C" EU5_ABI void SetCharacterAsDesignedHeirEffect_AssignTarget(CSetCharacterAsDesignedHeirEffect* self, EffectContext* context) { // GUESS: assigns the effect target
    constexpr u32 kSpecialAssignKind = 3U;
    constexpr u64 kFormatLength = 0x19ULL;
    constexpr u64 kBufferCapacity = 0x400ULL;
    constexpr u64 kMaxFormattedChars = 0x3FFULL;
    constexpr u32 kLogSourceLine = 0x1CU;
    constexpr u32 kLogLevel = 3U;
    constexpr u32 kLogFlags = 4U;

    if (context->target.kind == kSpecialAssignKind) {
        HandleSpecialAssign(self, context);
        return;
    }

    if (self->vtable->assignTarget(self, &context->target)) {
        return;
    }

    const char* locationDesc = context->sourceLocation->description;
    const char* targetName =
        (context->target.nameLength != 0U) ? context->target.name : kEmptyString;

    const StringView formatStr{kAssignErrorFormat, kFormatLength};
    char buffer[kBufferCapacity];
    FormatToNResult formatted;
    FormatAssignError(
        &formatted,
        buffer,
        kMaxFormattedChars,
        &formatStr,
        &targetName,
        &locationDesc);

    *formatted.out = 0;

    const u64 clampedLength =
        (formatted.size < kBufferCapacity) ? formatted.size : kBufferCapacity;
    const StringView message{buffer, clampedLength};

    LogMessage(kLogSourceFile, kLogSourceLine, kLogLevel, kLogFlags, &message);
}
