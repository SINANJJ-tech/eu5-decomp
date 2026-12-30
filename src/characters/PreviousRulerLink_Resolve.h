#pragma once
#include "../common/abi.h"

struct Scope { // GUESS: tagged scope value
    unsigned short kind;      // +0x00 // GUESS: scope type tag
    unsigned short flags;     // +0x02 // GUESS: scope value flags
    unsigned int pad04;
    unsigned long long value; // +0x08 // GUESS: scope payload value
};

static_assert(__builtin_offsetof(Scope, kind) == 0x00);
static_assert(__builtin_offsetof(Scope, flags) == 0x02);
static_assert(__builtin_offsetof(Scope, value) == 0x08);
static_assert(sizeof(Scope) == 0x10);

struct LinkContext { // GUESS: scope link evaluation context
    Scope* current;             // +0x00 // GUESS: current input scope
    unsigned char pad08[24];
    unsigned char quiet;        // +0x20 // GUESS: suppresses error reporting when nonzero
    unsigned char pad21[15];
    unsigned char diagnostic[8]; // +0x30 // GUESS: diagnostic target passed to error reporter
    unsigned char suppressed;   // +0x38 // GUESS: suppresses error reporting when nonzero
};

static_assert(__builtin_offsetof(LinkContext, current) == 0x00);
static_assert(__builtin_offsetof(LinkContext, quiet) == 0x20);
static_assert(__builtin_offsetof(LinkContext, diagnostic) == 0x30);
static_assert(__builtin_offsetof(LinkContext, suppressed) == 0x38);

struct CPreviousRulerLink {
    void* unknown_00; // +0x00
    int nameIndex;    // +0x08 // GUESS: index into global link name table
};

static_assert(__builtin_offsetof(CPreviousRulerLink, nameIndex) == 0x08);

struct ValidityInterface;

struct ValidityVtable { // GUESS: vtable for ValidityInterface
    void* unknown_00;                                         // +0x00
    unsigned char (EU5_ABI *isValid)(ValidityInterface* self); // +0x08 // GUESS: returns nonzero when object is valid
};

static_assert(__builtin_offsetof(ValidityVtable, isValid) == 0x08);

struct ValidityInterface { // GUESS: object validity interface
    ValidityVtable* vtable; // +0x00 // GUESS: vtable pointer
};

struct Government { // GUESS: country government subobject
    unsigned char unknown_00;
};

struct Country { // GUESS: country object
    unsigned char pad00[0x08];
    ValidityInterface validity; // +0x08 // GUESS: validity interface subobject
    unsigned char pad10[0x33D0];
    Government government;      // +0x33E0 // GUESS: country government subobject
};

static_assert(__builtin_offsetof(Country, validity) == 0x08);
static_assert(__builtin_offsetof(Country, government) == 0x33E0);

struct Character { // GUESS: character object
    unsigned char pad00[0x08];
    unsigned int id; // +0x08 // GUESS: character ID
};

static_assert(__builtin_offsetof(Character, id) == 0x08);

struct NameEntry { // GUESS: small-string or external-pointer name record
    union {
        const char* external; // +0x00 // GUESS: external string pointer when high bit of byte 15 is set
        char text[16];        // +0x00 // GUESS: inline string buffer
    };
};

static_assert(sizeof(NameEntry) == 0x10);

struct NameTable { // GUESS: reader-locked table of name entries
    unsigned char pad00[0x68];
    NameEntry** entries; // +0x68 // GUESS: array of name entry pointers
    unsigned int pad70;
    int count;           // +0x74 // GUESS: number of entries in table
    unsigned char pad78[8];
    unsigned int state;  // +0x80 // GUESS: atomic reader-writer lock state
};

static_assert(__builtin_offsetof(NameTable, entries) == 0x68);
static_assert(__builtin_offsetof(NameTable, count) == 0x74);
static_assert(__builtin_offsetof(NameTable, state) == 0x80);

struct ErrorMessage { // GUESS: fixed-capacity 512-byte error message buffer
    char buffer[512]; // +0x00 // GUESS: text buffer
    int length;       // +0x200 // GUESS: formatted string length
};

struct StringView { // GUESS: non-owning string view
    const char* text;       // +0x00 // GUESS: pointer to string bytes
    unsigned int length;    // +0x08 // GUESS: byte length of string
    unsigned char flags;    // +0x0C // GUESS: string view flags
    unsigned char pad0D[3];
};

union LinkScratch { // GUESS: shared stack storage for lookup key and error message
    unsigned int key;     // +0x00 // GUESS: country lookup ID
    ErrorMessage message; // +0x00 // GUESS: formatted error message buffer
};

extern "C" NameEntry gDefaultNameEntry;  // GUESS: fallback name entry when index is out of bounds
extern "C" NameTable* gNameTable;        // GUESS: global link name table pointer
extern "C" Government* gFallbackGovernment; // GUESS: fallback government pointer
extern "C" const char kInvalidCountryFormat[]; // GUESS: format string for invalid country error

extern "C" EU5_ABI Country* Country_ResolveById(unsigned int* countryId); // GUESS: resolves a country by ID
extern "C" EU5_ABI Character* GetPreviousRuler(Government* government); // GUESS: returns previous ruler character for a government
extern "C" EU5_ABI int FormatString(char* buffer, unsigned int capacity, const char* format, const char* arg); // GUESS: formats text into a buffer
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: returns length of a null-terminated string
extern "C" EU5_ABI void ReportLinkError(StringView* view, unsigned char* diagnostic, unsigned int severity); // GUESS: reports a link resolution error

extern "C" EU5_ABI Scope* PreviousRulerLink_Resolve(
    CPreviousRulerLink* self,
    Scope* out,
    LinkContext* context
); // GUESS: resolves previous ruler character scope from current country scope
