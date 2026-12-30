#include "RulerTermManager_MarkCacheActive.h"

// Transitions the manager's cache state to active. If the cache is not
// currently in the cleared state and the assertion has not yet been reported,
// formats and reports an assertion failure once before updating the state.
extern "C" EU5_ABI void RulerTermManager_MarkCacheActive(CRulerTermManager* self) { // GUESS: transitions cache state to active
    constexpr u32 kCacheStateCleared = 1U;
    constexpr u32 kCacheStateActive = 2U;
    constexpr u64 kBufferCapacity = 0x400ULL;
    constexpr u64 kMaxFormattedChars = 0x3FFULL;
    constexpr u64 kFormatStringLength = 0x15ULL;
    constexpr u32 kAssertFileLine = 0xE7U;
    constexpr u32 kAssertLevel = 3U;
    constexpr u32 kAssertFlags = 4U;

    if (self->cacheState != kCacheStateCleared && gCacheStateAssertReported == 0U) {
        u32 sourceLine = 0U;
        const char* sourceFile = kAssertSourceFilePlaceholder;
        const char* assertExpr = kAssertExpressionText;
        const void* assertKind = kAssertKindData;

        StringView formatView{kAssertFormatString, kFormatStringLength};

        char messageBuffer[kBufferCapacity];
        FormatToNResult formatted = FormatAssertionMessage(
            messageBuffer,
            kMaxFormattedChars,
            &formatView,
            assertKind,
            &sourceFile,
            &sourceLine,
            &assertExpr);

        *formatted.out = static_cast<char>(0);

        u64 clampedSize = (formatted.size < kBufferCapacity) ? formatted.size : kBufferCapacity;
        StringView messageView{messageBuffer, clampedSize};

        LogMessage(
            kAssertReporterFile,
            kAssertFileLine,
            kAssertLevel,
            kAssertFlags,
            &messageView);

        gCacheStateAssertReported = 1U;
    }

    self->cacheState = kCacheStateActive;
}
