#pragma once
#include "../common/abi.h"

constexpr unsigned short kCultureGroupScopeType = 0x12u; // GUESS: scope type ID for culture group
constexpr int kInvalidCultureGroupId = -1; // GUESS: sentinel for invalid culture group ID
constexpr int kErrorBufferCapacity = 0x200; // GUESS: formatted error buffer capacity
constexpr int kErrorBufferMaxLength = 0x1FF; // GUESS: maximum clamped error string length
constexpr unsigned char kSmallStringHeapFlag = 0x80u; // GUESS: flag bit indicating heap-allocated string
constexpr unsigned char kSmallStringInlineLengthMask = 0x0Fu; // GUESS: mask for inline string length

struct ScopeValue { // GUESS: tagged scope entry
    unsigned short type; // +0x00 GUESS: scope type code
    char padding02[6]; // +0x02
    int value; // +0x08 GUESS: scope payload ID
};

struct TriggerContext { // GUESS: evaluation context for trigger
    ScopeValue* scope; // +0x00 GUESS: active scope entry
    char padding08[0x18]; // +0x08
    unsigned char suppressError; // +0x20 GUESS: nonzero skips error reporting
};

struct CultureGroup; // GUESS: resolved culture group object

struct CultureGroupVTable { // GUESS: virtual table for culture group object
    void* reserved00; // +0x00
    unsigned char (EU5_ABI *isValid)(CultureGroup*); // +0x08 GUESS: returns nonzero if culture group is valid
};

struct CultureGroup { // GUESS: culture group object
    CultureGroupVTable* vtable; // +0x00 GUESS: virtual table pointer
    char padding08[0x28]; // +0x08
    void* mergedData; // +0x30 GUESS: non-null when culture group is merged
};

struct CIsMergedCultureGroup;

struct IsMergedCultureGroupVTable { // GUESS: virtual table for CIsMergedCultureGroup
    void* reserved00; // +0x00
    void* (EU5_ABI *getErrorTarget)(CIsMergedCultureGroup*); // +0x08 GUESS: returns error reporting target
};

struct CIsMergedCultureGroup {
    IsMergedCultureGroupVTable* vtable; // +0x00 GUESS: virtual table pointer
    void* nameStorage; // +0x08 GUESS: trigger name storage
};

struct ErrorStringView { // GUESS: string view passed to error reporter
    void* data; // +0x00 GUESS: pointer to string bytes
    int length; // +0x08 GUESS: string length
    unsigned char ownedFlag; // +0x0C GUESS: ownership flag
    char padding0D[3]; // +0x0D
};

struct SmallString { // GUESS: small-buffer-optimized string representation
    void* heapPtr; // +0x00 GUESS: pointer to heap string data
    int heapLength; // +0x08 GUESS: length when heap-allocated
    char padding0C[3]; // +0x0C
    unsigned char flags; // +0x0F GUESS: inline length and heap flag byte
};

struct MessageBufferBlock { // GUESS: stack buffer reused for ID lookup and formatted error text
    int cultureGroupId; // +0x00 GUESS: initial ID and start of text buffer
    char padding04[0x1FC]; // +0x04
    int formattedLength; // +0x200 GUESS: clamped formatted message length
};

extern "C" EU5_ABI CultureGroup* ResolveCultureGroup(int* id); // GUESS: resolves culture group from ID
extern "C" EU5_ABI int FormatString(char* buffer, int capacity, const char* format, const char* arg); // GUESS: formats error message into buffer
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for invalid scope error
extern "C" const char kScopeLabel[]; // GUESS: subject name argument for error message
extern "C" EU5_ABI int MeasureString(int* buffer); // GUESS: measures formatted string length
extern "C" EU5_ABI SmallString* GetTriggerName(void* nameStorage); // GUESS: retrieves trigger name string
extern "C" EU5_ABI void ReportTriggerError(ErrorStringView* triggerName, void* errorTarget, ErrorStringView* message); // GUESS: reports invalid scope error

extern "C" EU5_ABI unsigned char IsMergedCultureGroup_Evaluate(
    CIsMergedCultureGroup* self,
    TriggerContext* context); // GUESS: checks whether scoped culture group is merged
