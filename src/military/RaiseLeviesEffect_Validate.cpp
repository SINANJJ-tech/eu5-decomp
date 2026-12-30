#include "RaiseLeviesEffect_Validate.h"

// Checks whether the effect's levy type is set to the unspecified value.
// If unspecified, formats an error message with the effect's source location, logs it, and returns false; otherwise returns true.
extern "C" EU5_ABI bool RaiseLeviesEffect_Validate(const CRaiseLeviesEffect* effect) { // GUESS: validates levy type configuration
    constexpr i32 kUnspecifiedLevyType = 2;
    constexpr u64 kFormatLength = 0x2CULL;
    constexpr u64 kMessageBufferSize = 0x400ULL;
    constexpr u64 kMaxFormatChars = 0x3FFULL;
    constexpr u32 kSourceLine = 0x245U;
    constexpr u32 kLogCategory = 0x0DU;
    constexpr u32 kLogSeverity = 4U;

    const i32 levyType = effect->levyType;
    if (levyType == kUnspecifiedLevyType) {
        const StringView formatStr{
            kMissingLevyTypeFormat,
            kFormatLength,
        };

        char messageBuffer[kMessageBufferSize];
        const FormatToNResult formatted = FormatLocationMessageToN(
            messageBuffer,
            kMaxFormatChars,
            &formatStr,
            &effect->sourceLocation);

        *formatted.out = 0;

        const u64 messageLen = (formatted.size < kMessageBufferSize) ? formatted.size : kMessageBufferSize;
        const StringView message{messageBuffer, messageLen};

        LogMessage(
            kSourceFilePath,
            kSourceLine,
            kLogCategory,
            kLogSeverity,
            &message);
        return false;
    }

    return true;
}
