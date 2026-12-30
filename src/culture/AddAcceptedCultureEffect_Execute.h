#pragma once
#include "../common/abi.h"

constexpr unsigned short kCountryScopeKind = 8u; // GUESS: scope kind ID for country
constexpr unsigned short kCultureScopeCode = 0x12u; // GUESS: scope code ID for culture
constexpr int kInvalidScopeId = -1; // GUESS: sentinel for invalid scope ID
constexpr unsigned int kErrorBufferCapacity = 0x200u; // GUESS: formatted error buffer capacity
constexpr int kErrorBufferMaxLength = 0x1FF; // GUESS: maximum clamped error string length

struct CultureScopeData { // GUESS: tagged scope entry
    unsigned short kind; // +0x00 GUESS: scope kind code
    unsigned char padding02[6]; // +0x02
    int value; // +0x08 GUESS: scope payload ID
};

struct TargetCultureContext { // GUESS: holder for current scope data
    CultureScopeData* data; // +0x00 GUESS: pointer to active scope entry
};

struct CAddAcceptedCultureEffect {
    unsigned char padding00[0x10]; // +0x00
    void* sourceScope; // +0x10 GUESS: source scope field
    unsigned char padding18[0x50 - 0x18]; // +0x18
    void* targetScope; // +0x50 GUESS: target scope field
};

union ScopeBufferWord { // GUESS: dual-width scope tag view
    int dword0; // +0x00 GUESS: 32-bit scope ID
    struct { // GUESS: 16-bit split tag view
        unsigned short code; // +0x00 GUESS: 16-bit scope code
        unsigned short padding02; // +0x02
    } parts; // +0x00 GUESS: split word view
};

struct ScopeBufferInfo { // GUESS: scope evaluation output layout
    ScopeBufferWord word; // +0x00 GUESS: scope tag or ID
    unsigned char padding04[4]; // +0x04
    int value; // +0x08 GUESS: evaluated scope payload ID
    unsigned char padding0C[0x200 - 12]; // +0x0C
};

union ScopeBufferData { // GUESS: buffer shared between scope evaluation and error text
    ScopeBufferInfo info; // +0x00 GUESS: structured scope view
    char text[0x200]; // +0x00 GUESS: formatted error text buffer
};

struct CultureEffectErrorParams { // GUESS: stack frame for error reporting
    void* buffer; // +0x00 GUESS: pointer to formatted error buffer
    int code; // +0x08 GUESS: measured error message length
    unsigned char flag; // +0x0C GUESS: ownership flag
    unsigned char padding0D[3]; // +0x0D
    ScopeBufferData bufferData; // +0x10 GUESS: shared scope and text buffer
    int formattedLength; // +0x210 GUESS: clamped formatted length
    unsigned char padding214[4]; // +0x214
};

struct CultureObject; // GUESS: resolved culture object

struct CultureObjectVTable { // GUESS: virtual table for culture object
    void* reserved00; // +0x00
    bool (EU5_ABI *isValid)(CultureObject* self); // +0x08 GUESS: returns true if culture object is valid
};

struct CultureObject { // GUESS: resolved culture object with ID
    const CultureObjectVTable* vtable; // +0x00 GUESS: virtual table pointer
    int id; // +0x08 GUESS: culture ID
};

extern "C" EU5_ABI void* Country_ResolveById2(ScopeBufferData* buffer); // GUESS: resolves country context from scope buffer
extern "C" EU5_ABI void ScopeExpression_Evaluate(
    void* targetScope,
    ScopeBufferData* buffer,
    TargetCultureContext* target,
    void* sourceScope,
    int flagsA,
    int flagsB); // GUESS: evaluates target culture scope into buffer
extern "C" EU5_ABI CultureObject* ResolveCulture(int* cultureId); // GUESS: resolves culture object from ID
extern "C" EU5_ABI bool CanAddAcceptedCulture(void* countryContext, int cultureId); // GUESS: checks if culture can be accepted
extern "C" EU5_ABI void ApplyAcceptedCulture(void* countryContext, int cultureId, unsigned char acceptedFlag); // GUESS: marks culture as accepted
extern "C" EU5_ABI int FormatString(char* buffer, unsigned int capacity, const char* format, const char* arg); // GUESS: formats invalid culture error message
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for invalid scope error
extern "C" const char kErrorSubjectName[]; // GUESS: subject name argument for error message
extern "C" EU5_ABI int MeasureString(ScopeBufferData* buffer); // GUESS: measures formatted error message length
extern "C" EU5_ABI void ReportEffectError(CAddAcceptedCultureEffect* self, CultureEffectErrorParams* params); // GUESS: reports invalid culture error

extern "C" EU5_ABI void AddAcceptedCultureEffect_Execute(
    CAddAcceptedCultureEffect* self,
    TargetCultureContext* target); // GUESS: resolves country and culture then adds accepted culture
