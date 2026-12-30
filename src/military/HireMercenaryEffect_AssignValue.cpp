#include "HireMercenaryEffect_AssignValue.h"

// The effect delegates one value kind to a fallback handler and tries virtual assignment for the rest.
// If virtual assignment fails, it logs the value text and source location.
extern "C" EU5_ABI void HireMercenaryEffect_AssignValue(CHireMercenaryEffect* self, AssignContext* context) { // GUESS: assigns an effect value
    constexpr u32 kFallbackAssignKind = 3U;
    constexpr u64 kFormatLength = 0x19ULL;
    constexpr u64 kBufferCapacity = 0x400ULL;
    constexpr u64 kMaxFormattedChars = 0x3FFULL;
    constexpr u32 kLogSourceLine = 0x1CU;
    constexpr u32 kLogSeverity = 3U;
    constexpr u32 kLogChannel = 4U;

    if (context->value.kind == kFallbackAssignKind) {
        return HandleSpecialAssign(self, context);
    }

    if (self->vtable->tryAssignValue(self, &context->value)) {
        return;
    }

    const char* locationText = context->sourceLocation->locationText;
    const char* assignText =
        (context->value.textLength != 0U) ? context->value.text : kEmptyString;

    const StringView format{kAssignErrorFormat, kFormatLength};
    char buffer[kBufferCapacity];
    const FormatToNResult formatted = FormatAssignError(
        buffer,
        kMaxFormattedChars,
        &format,
        &assignText,
        &locationText);

    *formatted.out = 0;

    const u64 messageLength =
        (formatted.size < kBufferCapacity) ? formatted.size : kBufferCapacity;
    const StringView message{buffer, messageLength};

    LogMessage(kLogSourceFile, kLogSourceLine, kLogSeverity, kLogChannel, &message);
}
