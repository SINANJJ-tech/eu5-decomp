#pragma once
#include "../common/abi.h"

constexpr unsigned short kLocationScopeKind = 7u; // GUESS: scope kind representing a location
constexpr unsigned short kDynastyScopeKind = 12u; // GUESS: scope kind representing a dynasty
constexpr unsigned char kExternalStringFlag = 0x80u; // GUESS: high bit indicating external string pointer
constexpr unsigned int kWriterLockBit = 1u; // GUESS: bit indicating an active writer
constexpr unsigned int kReaderLockIncrement = 2u; // GUESS: per-reader increment in lock state
constexpr int kAtomicSeqCst = 5; // GUESS: sequentially consistent atomic memory order
constexpr int kAtomicRelaxed = 0; // GUESS: relaxed atomic memory order
constexpr unsigned int kErrorBufferCapacity = 512u; // GUESS: capacity of diagnostic message buffer
constexpr int kMaxErrorMessageLength = 511; // GUESS: maximum non-null diagnostic message length
constexpr unsigned int kReportSeverity = 1u; // GUESS: diagnostic report severity or mode

struct Scope { // GUESS: typed script scope value
    union {
        unsigned int header; // +0x00 GUESS: combined scope header bits
        unsigned short kind; // +0x00 GUESS: scope type discriminator
    };
    unsigned int pad_04;
    unsigned long long value; // +0x08 GUESS: scope object identifier or payload
};

struct LinkContext { // GUESS: script link evaluation context
    Scope* current; // +0x00 GUESS: current input scope
    unsigned char unknown_08[24];
    unsigned char quiet; // +0x20 GUESS: suppresses error reporting when non-zero
    unsigned char pad_21[15];
    unsigned char diagnostic[8]; // +0x30 GUESS: diagnostic target passed to error reporter
    unsigned char suppressed; // +0x38 GUESS: secondary flag suppressing error reporting
};

struct CLastDynastyInLocationLink {
    void* vtable; // +0x00 GUESS: virtual function table pointer
    int nameIndex; // +0x08 GUESS: index into global link name table
};

struct Location; // GUESS: world location entity

struct LocationVtable { // GUESS: virtual function table for location
    void* unknown_00[12];
    unsigned char (EU5_ABI *isValid)(Location* self); // +0x60 GUESS: checks whether location is valid
};

struct Location { // GUESS: world location entity
    LocationVtable* vtable; // +0x00 GUESS: virtual function table pointer
    unsigned char unknown_08[0xE0];
    unsigned int* dynastyHistory; // +0xE8 GUESS: array of historical dynasty IDs
    unsigned int pad_f0;
    int dynastyCount; // +0xF4 GUESS: number of entries in dynasty history
};

struct LocationRegistry { // GUESS: global table of location objects
    unsigned char unknown_00[0x150];
    Location** entries; // +0x150 GUESS: array of location pointers
    unsigned int pad_158;
    int count; // +0x15C GUESS: number of location entries
};

struct NameEntry { // GUESS: inline-or-external string record
    union {
        const char* external; // +0x00 GUESS: pointer to external string when flagged
        char text[16]; // +0x00 GUESS: inline string buffer with storage flag in last byte
    };
};

struct NameTable { // GUESS: reader-locked table of link names
    unsigned char unknown_00[0x68];
    NameEntry** entries; // +0x68 GUESS: array of name entry pointers
    unsigned int pad_70;
    int count; // +0x74 GUESS: number of name entries
    unsigned char pad_78[8];
    unsigned int lockState; // +0x80 GUESS: reader-writer lock state word
};

struct ErrorMessage { // GUESS: stack buffer for formatted diagnostic message
    char buffer[512]; // +0x00 GUESS: formatted message text
    int length; // +0x200 GUESS: clamped message length
};

struct StringView { // GUESS: string view passed to diagnostic reporter
    const char* text; // +0x00 GUESS: pointer to message text
    unsigned int length; // +0x08 GUESS: measured message length
    unsigned char flags; // +0x0C GUESS: view flags
};

extern "C" NameEntry gDefaultNameEntry; // GUESS: default name entry when lookup fails
extern "C" Location* gDefaultLocation; // GUESS: fallback location when resolution fails
extern "C" int gLocationRegistryReady; // GUESS: non-zero when location registry is initialized
extern "C" LocationRegistry* gGameState; // GUESS: pointer to global location registry
extern "C" NameTable* gNameTable; // GUESS: pointer to global link name table
extern "C" const char kInvalidFromScopeFormat[]; // GUESS: format string for a value that is invalid in the scope
extern "C" EU5_ABI int FormatString(char* buffer, unsigned int capacity, const char* format, const char* name); // GUESS: formats diagnostic message into buffer
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: computes length of null-terminated string
extern "C" EU5_ABI void ReportLinkError(StringView* view, unsigned char* diagnostic, unsigned int severity); // GUESS: reports formatted script diagnostic

extern "C" EU5_ABI Scope* LastDynastyInLocationLink_Evaluate(CLastDynastyInLocationLink* link, Scope* out, LinkContext* context); // GUESS: evaluates link to last dynasty in location
