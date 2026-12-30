#pragma once
#include "../common/abi.h"

static_assert(sizeof(void*) == 8);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned char) == 1);

struct CDynamicHistoricalEventFireYearTrigger;
struct ParseContext; // GUESS: script parser context

struct TriggerVTable { // GUESS: trigger virtual method table
    unsigned char pad00[0x120];
    void (EU5_ABI *handleForwardedKey)(CDynamicHistoricalEventFireYearTrigger* self, ParseContext* context, unsigned int value); // +0x120 // GUESS: handles a forwarded key
};

static_assert(__builtin_offsetof(TriggerVTable, handleForwardedKey) == 0x120);

struct TriggerInfo { // GUESS: trigger metadata
    unsigned char unknown_00;
};

struct FireYearField { // GUESS: fire year storage
    unsigned char unknown_00;
};

struct CDynamicHistoricalEventFireYearTrigger {
    const TriggerVTable* vtable; // +0x00 // GUESS: virtual method table
    TriggerInfo triggerInfo; // +0x08 // GUESS: trigger metadata
    unsigned char pad09[0xE7];
    FireYearField fireYear; // +0xF0 // GUESS: parsed fire year
};

static_assert(__builtin_offsetof(CDynamicHistoricalEventFireYearTrigger, vtable) == 0x00);
static_assert(__builtin_offsetof(CDynamicHistoricalEventFireYearTrigger, triggerInfo) == 0x08);
static_assert(__builtin_offsetof(CDynamicHistoricalEventFireYearTrigger, fireYear) == 0xF0);

struct SourceLocationHolder { // GUESS: source location container
    unsigned char pad00[0x70];
    const void* locationValue; // +0x70 // GUESS: location for error reporting
};

static_assert(__builtin_offsetof(SourceLocationHolder, locationValue) == 0x70);

struct ParseContext { // GUESS: script parser context
    unsigned char pad00[0x20];
    const SourceLocationHolder* locationHolder; // +0x20 // GUESS: current source location container
    unsigned char pad28[0x08];
    const char* tokenData; // +0x30 // GUESS: current token text
    unsigned char pad38[0x04];
    unsigned int tokenLength; // +0x3C // GUESS: current token length
};

static_assert(__builtin_offsetof(ParseContext, locationHolder) == 0x20);
static_assert(__builtin_offsetof(ParseContext, tokenData) == 0x30);
static_assert(__builtin_offsetof(ParseContext, tokenLength) == 0x3C);

struct StringView { // GUESS: non-owning string view
    const char* data; // +0x00 // GUESS: character data
    unsigned long long size; // +0x08 // GUESS: byte count
};

static_assert(sizeof(StringView) == 0x10);
static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, size) == 0x08);

struct FormatToNResult { // GUESS: bounded formatting result
    char* out; // +0x00 // GUESS: end of written text
    unsigned long long size; // +0x08 // GUESS: untruncated text length
};

static_assert(sizeof(FormatToNResult) == 0x10);
static_assert(__builtin_offsetof(FormatToNResult, out) == 0x00);
static_assert(__builtin_offsetof(FormatToNResult, size) == 0x08);

extern "C" EU5_ABI void ReadFireYearField(ParseContext* context, FireYearField* outField, unsigned int flags); // GUESS: reads the fire year field
extern "C" EU5_ABI const void* GetTriggerName(TriggerInfo* triggerInfo); // GUESS: retrieves trigger name data
extern "C" EU5_ABI void FormatToN(FormatToNResult* result, char* buffer, unsigned int maxChars, const StringView* format, const char* const* token, const void* triggerName, const void* const* location); // GUESS: formats a bounded error message
extern "C" EU5_ABI void LogMessage(const char* sourceFile, unsigned int lineNumber, unsigned int logLevel, unsigned int logCategory, const StringView* message); // GUESS: logs a script parsing error

extern "C" const char kEmptyString[]; // GUESS: fallback for an empty token
extern "C" const char kParseErrorFormat[]; // GUESS: error message format
extern "C" const char kTriggerLogSourceFile[]; // GUESS: source file for logging

extern "C" EU5_ABI void DynamicHistoricalEventFireYearTrigger_ParseKey(CDynamicHistoricalEventFireYearTrigger* self, ParseContext* context, unsigned int keyId, unsigned int extraArg); // GUESS: parses a trigger key
