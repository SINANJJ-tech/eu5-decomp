#include "TacticalMilitaryObjectiveGroupManager_RebuildCache.h"

// Resets the cached item count and repopulates the cached objective list from
// group storage. If the cache was not in the cleared state and the assertion
// has not yet been reported, logs an assertion failure once before marking the
// cache active.
extern "C" EU5_ABI void TacticalMilitaryObjectiveGroupManager_RebuildCache( // GUESS: rebuilds cached objective items
    CTacticalMilitaryObjectiveGroupManager* self) {
    constexpr u32 kCacheStateCleared = 1U;
    constexpr u32 kCacheStateActive = 2U;
    constexpr u64 kAssertBufferSize = 0x400ULL;
    constexpr u64 kAssertFormatLen = 0x15ULL;
    constexpr u32 kAssertSourceLine = 0xE7U;
    constexpr u32 kAssertCategory = 3U;
    constexpr u32 kAssertSeverity = 4U;

    self->cachedItems.count = 0U;
    PopulateCachedItems(&self->groupStorage, &self->cachedItems);

    if (self->cacheState != kCacheStateCleared && gCacheStateAssertReported == 0U) {
        u32 callsiteLine = 0U;
        const char* const callsiteFile = kAssertSourceFilePlaceholder;
        const char* const failedExpr = kAssertExpressionText;
        const StringView formatStr = {kAssertFormatString, kAssertFormatLen};
        const void* const assertLabel = kAssertKindData;

        char buffer[kAssertBufferSize];
        const FormatToNResult formatResult = FormatAssertionMessage(
            buffer,
            kAssertBufferSize - 1ULL,
            &formatStr,
            assertLabel,
            &callsiteFile,
            &callsiteLine,
            &failedExpr);

        *formatResult.out = static_cast<char>(0);
        const u64 clampedLen =
            formatResult.size < kAssertBufferSize ? formatResult.size : kAssertBufferSize;

        const StringView message = {buffer, clampedLen};
        LogMessage(
            kAssertReporterFile,
            kAssertSourceLine,
            kAssertCategory,
            kAssertSeverity,
            &message);

        gCacheStateAssertReported = 1U;
    }

    self->cacheState = kCacheStateActive;
}
