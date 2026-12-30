#pragma once
#include "../common/abi.h"

enum : unsigned short { // GUESS: dialect target tag constants
    kDialectTargetTag = 0x12, // GUESS: expected tag for dialect target
};

enum : int { // GUESS: dialect effect integer constants
    kInvalidDialectTargetId = -1, // GUESS: sentinel for missing target id
    kMaxErrorMessageLength = 0x1FF, // GUESS: maximum clamped formatted message length
};

enum : unsigned int { // GUESS: dialect buffer size constants
    kEffectBufferSize = 0x200u, // GUESS: byte capacity of error message buffer
};

struct TaggedValue { // GUESS: tagged scope value record
    unsigned short tag; // +0x00 // GUESS: scope type tag
    char pad_02[6]; // +0x02
    int value; // +0x08 // GUESS: target identifier
};

struct EffectBuffer { // GUESS: scratch buffer for lookup and error formatting
    int value; // +0x00 // GUESS: target id or start of formatted message
    char pad_04[0x1FC]; // +0x04
    int status; // +0x200 // GUESS: formatted message length
};

struct CChangeDialectEffect {
    char pad_00[0x10]; // +0x00
    char unknown_10; // +0x10
    char pad_11[0x3F]; // +0x11
    char unknown_50; // +0x50
};

struct Culture; // GUESS: target object whose dialect is changed
struct DialectObject; // GUESS: resolved dialect object

using DialectTargetVirtualFn = bool (EU5_ABI*)(Culture* self); // GUESS: virtual validity check on target
using DialectObjectVirtualFn = bool (EU5_ABI*)(DialectObject* self); // GUESS: virtual validity check on dialect

struct Culture { // GUESS: target object holding a dialect pointer
    DialectTargetVirtualFn* vtable; // +0x00 // GUESS: virtual function table pointer
    char pad_08[0x18]; // +0x08
    DialectObject* dialect; // +0x20 // GUESS: assigned dialect object
};

struct DialectObject { // GUESS: validatable dialect object
    DialectObjectVirtualFn* vtable; // +0x00 // GUESS: virtual function table pointer
};

struct ErrorReportArgs { // GUESS: arguments passed to error reporting helper
    EffectBuffer* buffer; // +0x00 // GUESS: pointer to formatted message buffer
    int messageCode; // +0x08 // GUESS: measured message length or code
    char flag; // +0x0C // GUESS: error reporting flag
    char pad_0D[3]; // +0x0D
};

extern "C" EU5_ABI Culture* ResolveCulture(EffectBuffer* buffer); // GUESS: resolves the culture from the id in the buffer
extern "C" EU5_ABI void ScopeExpression_Evaluate(void* field50, EffectBuffer* buffer, TaggedValue** tagged, void* field10, int arg5, int arg6); // GUESS: evaluates dialect source into buffer
extern "C" EU5_ABI DialectObject* LookupDialectObject(EffectBuffer* buffer); // GUESS: looks up dialect object from buffer
extern "C" EU5_ABI int FormatString(EffectBuffer* buffer, unsigned int size, const char* format, const char* argument); // GUESS: formats diagnostic message into buffer
extern "C" EU5_ABI int MeasureString(EffectBuffer* buffer); // GUESS: computes length or hash of formatted message
extern "C" EU5_ABI void ReportEffectError(CChangeDialectEffect* self, ErrorReportArgs* args); // GUESS: reports invalid target error

extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for invalid target message
extern "C" const char kDialectErrorArgument[]; // GUESS: argument string for invalid target message

extern "C" EU5_ABI void ChangeDialectEffect_Execute(CChangeDialectEffect* self, TaggedValue** tagged); // GUESS: executes dialect change effect
