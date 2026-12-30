#pragma once
#include "../common/abi.h"

enum : unsigned short { // GUESS: artwork scope tag constants
    kArtTag = 0x26, // GUESS: expected tag for artwork scope data
};

enum : int { // GUESS: artwork worth effect integer constants
    kInvalidArtId = -1, // GUESS: sentinel for missing artwork identifier
    kMaxArtErrorLength = 0x1FF, // GUESS: maximum clamped formatted message length
};

enum : long long { // GUESS: artwork worth fixed-point constants
    kWorthScale = 100000LL, // GUESS: fixed-point multiplier for artwork worth
};

enum : unsigned long long { // GUESS: artwork error buffer constants
    kArtErrorBufferSize = 0x200ULL, // GUESS: byte capacity of error message buffer
};

struct TaggedArtData { // GUESS: tagged scope value for artwork
    unsigned short tag; // +0x00 // GUESS: scope type tag
    char pad_02[6]; // +0x02
    int value; // +0x08 // GUESS: artwork identifier
};

struct ChangeArtContext { // GUESS: execution context for artwork worth effect
    TaggedArtData* tagged; // +0x00 // GUESS: pointer to tagged artwork data
    char pad_08[0x20]; // +0x08
    void* unknown_28; // +0x28
};

struct CChangeArtWorthEffect {
    char pad_00[0x10]; // +0x00
    void* unknown_10; // +0x10
    char pad_18[0x28]; // +0x18
    void* unknown_40; // +0x40
};

struct ArtScratchBuffer { // GUESS: scratch buffer for lookup and error formatting
    int prefix; // +0x00 // GUESS: artwork id or start of formatted message
    char rest[508]; // +0x04 // GUESS: remaining message buffer bytes
    int status; // +0x200 // GUESS: formatted message length
};

struct ArtObject; // GUESS: artwork object whose worth is updated

struct ArtObjectVTable { // GUESS: virtual function table for artwork object
    void* unknown_00; // +0x00
    bool (EU5_ABI* isValid)(ArtObject* self); // +0x08 // GUESS: returns whether the artwork object is valid
};

struct ArtObject { // GUESS: artwork instance with worth value
    ArtObjectVTable* vtable; // +0x00 // GUESS: virtual function table pointer
    char pad_08[0x10]; // +0x08
    void* baseDefinition; // +0x18 // GUESS: pointer to base artwork definition
    char pad_20[0x38]; // +0x20
    long long worth; // +0x58 // GUESS: current scaled artwork worth
};

struct ArtBaseDefinition { // GUESS: base artwork definition holding default worth
    char pad_00[0x1E0]; // +0x00
    int baseWorth; // +0x1E0 // GUESS: default unscaled artwork worth
};

struct ErrorCallbackPacket { // GUESS: error report payload
    ArtScratchBuffer* buffer; // +0x00 // GUESS: pointer to formatted message buffer
    int code; // +0x08 // GUESS: computed message length or code
    char flag; // +0x0C // GUESS: error reporting flag
    char pad_0D[7]; // +0x0D
};

extern "C" EU5_ABI ArtObject* LookupArtObject(ArtScratchBuffer* buffer); // GUESS: looks up artwork object by id in buffer
extern "C" EU5_ABI int EvaluateExpression(void** field40Addr, ChangeArtContext* ctx, void* ctxField28, void** field10Addr); // GUESS: evaluates unscaled worth delta
extern "C" EU5_ABI int FormatString(char* dest, unsigned long long size, const char* format, const char* arg); // GUESS: formats diagnostic message into buffer
extern "C" EU5_ABI int MeasureString(ArtScratchBuffer* buffer, unsigned long long unusedSize, const char* unusedFormat, const char* unusedArg, ArtScratchBuffer* stackBuffer); // GUESS: measures the length of the text
extern "C" EU5_ABI int ReportEffectError(CChangeArtWorthEffect* state, ErrorCallbackPacket* packet); // GUESS: reports invalid artwork error

extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for invalid artwork message
extern "C" const char kScopeLabel[]; // GUESS: argument string for invalid artwork message

extern "C" EU5_ABI void ChangeArtWorthEffect_Execute(CChangeArtWorthEffect* state, ChangeArtContext* ctx); // GUESS: executes artwork worth change effect
