#pragma once
#include "../common/abi.h"

constexpr unsigned short kPopulationScopeKind = 13u; // GUESS: scope kind for a population
constexpr unsigned short kPopTypeScopeKind = 112u; // GUESS: scope kind for a pop type
constexpr unsigned int kInvalidEntityId = ~0u; // GUESS: sentinel ID for an invalid entity
constexpr unsigned char kSmallStringExternalFlag = 0x80u; // GUESS: high bit indicating external string storage
constexpr unsigned int kReaderLockIncrement = 2u; // GUESS: reader count increment in lockState
constexpr unsigned int kWriterLockMask = 1u; // GUESS: writer exclusion bit in lockState
constexpr unsigned int kMessageBufferCapacity = 512u; // GUESS: capacity of the diagnostic message buffer
constexpr int kMessageMaxLength = 511; // GUESS: maximum stored message length excluding null terminator
constexpr unsigned int kDiagnosticSeverity = 1u; // GUESS: severity passed to diagnostic reporting

struct Scope { // GUESS: tagged scope value
    union {
        unsigned int header; // +0x00 GUESS: combined scope header field
        unsigned short kind; // +0x00 GUESS: scope type tag
    };
    unsigned int pad04;
    unsigned long long value; // +0x08 GUESS: scope payload value
};

struct ScopeContext { // GUESS: evaluation context for scope links
    Scope* current; // +0x00 GUESS: currently active scope
    unsigned char pad08[24];
    unsigned char quiet; // +0x20 GUESS: suppresses error reporting when non-zero
    unsigned char pad21[15];
    unsigned char diagnostic[8]; // +0x30 GUESS: diagnostic target state
    unsigned char suppressed; // +0x38 GUESS: disables diagnostics when non-zero
};

struct CPopTypeLink {
    void* vtable; // +0x00 GUESS: pointer to link vtable
    int nameIndex; // +0x08 GUESS: index into the global name table
};

struct Population; // GUESS: population entity

struct PopulationVtable { // GUESS: virtual method table for Population
    void* unknown00;
    unsigned char (EU5_ABI *isValid)(Population* population); // +0x08 GUESS: checks whether the population is valid
};

struct PopType { // GUESS: population type descriptor
    unsigned char pad00[0x10];
    int id; // +0x10 GUESS: numeric identifier of the pop type
};

struct Population { // GUESS: population entity
    PopulationVtable* vtable; // +0x00 GUESS: pointer to population vtable
    unsigned char pad08[0x10];
    PopType* type; // +0x18 GUESS: pointer to this population's type
};

struct NameEntry { // GUESS: small-string-optimized name record
    union {
        const char* external; // +0x00 GUESS: pointer to external string buffer
        char text[16]; // +0x00 GUESS: inline string buffer with storage flag in last byte
    };
};

struct NameTable { // GUESS: synchronized table of name entries
    unsigned char pad00[0x68];
    NameEntry** entries; // +0x68 GUESS: array of pointers to name entries
    unsigned int pad70;
    int count; // +0x74 GUESS: number of entries in the table
    unsigned char pad78[8];
    unsigned int lockState; // +0x80 GUESS: reader-writer spinlock state
};

struct FormatBuffer { // GUESS: fixed-size buffer for formatted diagnostic text
    char buffer[512]; // +0x00 GUESS: formatted message bytes
    int length; // +0x200 GUESS: clamped length of the formatted message
};

struct StringView { // GUESS: non-owning string view passed to diagnostic reporting
    const char* text; // +0x00 GUESS: pointer to null-terminated message text
    unsigned int length; // +0x08 GUESS: length of the message text
    unsigned char flags; // +0x0C GUESS: string view flags
};

extern "C" NameEntry gDefaultNameEntry; // GUESS: fallback name entry returned when an index is out of bounds
extern "C" NameTable* gNameTable; // GUESS: global pointer to the name table
extern "C" const char kInvalidFromScopeFormat[]; // GUESS: format string for a value that is invalid in the scope

extern "C" EU5_ABI Population* LookupPop(unsigned int* key); // GUESS: resolves a population ID to a Population
extern "C" EU5_ABI int FormatString(char* buffer, unsigned int capacity, const char* format, const char* arg); // GUESS: formats a diagnostic message into a buffer
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: computes the length of a null-terminated string
extern "C" EU5_ABI void ReportLinkError(StringView* view, unsigned char* diagnostic, unsigned int severity); // GUESS: reports a formatted diagnostic message

extern "C" EU5_ABI Scope* PopTypeLink_Evaluate(CPopTypeLink* link, Scope* out, ScopeContext* context); // GUESS: evaluates a pop type scope link
