#include "DynamicHistoricalEventFireYearTrigger_ParseKey.h"

// One key invokes a virtual handler and another reads the fire year field.
// Other keys produce a log entry with the token, trigger name, and source location.
extern "C" EU5_ABI void DynamicHistoricalEventFireYearTrigger_ParseKey( // GUESS: parses a trigger key
    CDynamicHistoricalEventFireYearTrigger* self,
    ParseContext* context,
    unsigned int keyId,
    unsigned int extraArg) {
    constexpr unsigned int kKeyVirtualDispatch = 0x2D2u;
    constexpr unsigned int kKeyReadFireYear = 0x1B8u;
    constexpr unsigned int kBufferCapacity = 0x400u;
    constexpr unsigned int kMaxFormattedChars = 0x3FFu;
    constexpr unsigned long long kFormatStringLength = 0x22ULL;
    constexpr unsigned int kLogLineNumber = 0x324u;
    constexpr unsigned int kLogLevel = 3u;
    constexpr unsigned int kLogCategory = 4u;

    if (keyId == kKeyVirtualDispatch) {
        return self->vtable->handleForwardedKey(self, context, extraArg);
    }

    if (keyId == kKeyReadFireYear) {
        return ReadFireYearField(context, &self->fireYear, 0u);
    }

    const void* locationValue = context->locationHolder->locationValue;
    const void* triggerNameRef = GetTriggerName(&self->triggerInfo);
    const char* tokenText = (context->tokenLength != 0u)
        ? context->tokenData
        : kEmptyString;

    const StringView formatStr{kParseErrorFormat, kFormatStringLength};
    char buffer[kBufferCapacity];
    FormatToNResult formatResult{};
    FormatToN(
        &formatResult,
        buffer,
        kMaxFormattedChars,
        &formatStr,
        &tokenText,
        triggerNameRef,
        &locationValue);

    *formatResult.out = 0;

    const unsigned long long clampedLength = (formatResult.size < kBufferCapacity)
        ? formatResult.size
        : static_cast<unsigned long long>(kBufferCapacity);

    const StringView message{buffer, clampedLength};
    LogMessage(
        kTriggerLogSourceFile,
        kLogLineNumber,
        kLogLevel,
        kLogCategory,
        &message);
}
