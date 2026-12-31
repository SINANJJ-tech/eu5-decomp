#pragma once
#include "../common/abi.h"

constexpr unsigned short kReformTargetScopeKind = 0x13u; // GUESS: scope kind ID for reform target
constexpr int kInvalidReligionId = -1; // GUESS: sentinel for invalid target ID
constexpr unsigned long long kErrorBufferCapacity = 512; // GUESS: formatted error buffer capacity
constexpr int kErrorBufferMaxLength = 511; // GUESS: maximum clamped error string length

struct EffectDescription { // GUESS: tagged scope description
    unsigned short kind; // +0x00 GUESS: scope kind code
    char padding02[6]; // +0x02
    int value; // +0x08 GUESS: scope payload ID
};

struct EffectParams { // GUESS: parameters passed to effect execution
    EffectDescription* description; // +0x00 GUESS: pointer to scope description
    char padding08[0x20]; // +0x08
    void* evalContext; // +0x28 GUESS: context passed to flag evaluation
};

struct CSetNeedsReformEffect {
    char padding00[0x10]; // +0x00
    void* scopeData; // +0x10 GUESS: scope data field
    char padding18[0x28]; // +0x18
    void* valueExpression; // +0x40 GUESS: expression evaluated for reform flag
};

struct Religion; // GUESS: target object whose reform flag is updated

struct ReformTargetVTable { // GUESS: virtual table for reform target
    void* reserved00; // +0x00
    unsigned char (EU5_ABI *isValid)(Religion* self); // +0x08 GUESS: returns nonzero if target is valid
};

struct Religion { // GUESS: target object with reform flag
    const ReformTargetVTable* vtable; // +0x00 GUESS: virtual table pointer
    char padding08[0xE9]; // +0x08
    unsigned char needsReform; // +0xF1 GUESS: needs-reform boolean flag
};

struct ErrorReportFrame { // GUESS: stack frame holding error string view and buffer
    char* bufferPtr; // +0x00 GUESS: pointer to formatted error buffer
    int messageLength; // +0x08 GUESS: measured error message length
    unsigned char ownedFlag; // +0x0C GUESS: ownership flag
    char padding0D[7]; // +0x0D
    char buffer[512]; // +0x14 GUESS: target ID and formatted text buffer
    int clampedLength; // +0x214 GUESS: clamped format length
};

extern "C" EU5_ABI void* Religion_ResolveById(char* buffer); // GUESS: resolves the religion from the ID in the buffer
extern "C" EU5_ABI int EvaluateSubsidisedFlag(void* valueExpression, void* params, void* evalContext, void* scopeData); // GUESS: evaluates boolean flag to assign
extern "C" EU5_ABI int FormatString(char* buffer, unsigned long long capacity, const char* format, const char* arg); // GUESS: formats invalid target error message
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for invalid scope error
extern "C" const char kScopeLabel[]; // GUESS: subject name argument for error message
extern "C" EU5_ABI int MeasureString(char* buffer, unsigned long long capacity, const char* format, const char* arg, char* bufferCopy); // GUESS: measures formatted error message length
extern "C" EU5_ABI void ReportEffectError(CSetNeedsReformEffect* self, ErrorReportFrame* frame); // GUESS: reports invalid target error for effect

extern "C" EU5_ABI void SetNeedsReformEffect_Execute(
    CSetNeedsReformEffect* self,
    EffectParams* params); // GUESS: evaluates and applies needs-reform flag
