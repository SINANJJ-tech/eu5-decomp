#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;

struct ScopeValue { // GUESS: tagged scope
    unsigned short kind; // +0x00 GUESS: scope type
    unsigned short flags; // +0x02 GUESS: scope flags
    unsigned unknown_04;
    unsigned long long value; // +0x08 GUESS: scope payload
};

struct LinkContext { // GUESS: scope evaluation context
    ScopeValue* current; // +0x00 GUESS: active scope
    Byte pad08[24];
    Byte quiet; // +0x20 GUESS: quiet mode
    Byte pad21[15];
    Byte diagnostic[8]; // +0x30 GUESS: diagnostic state
    Byte suppressed; // +0x38 GUESS: suppress diagnostics
};

struct CRulerOrHeirIfRegentLink { // GUESS: link object layout
    void* vtable; // +0x00 GUESS: virtual method table
    int nameIndex; // +0x08 GUESS: link name index
};

struct Validity; // GUESS: validity interface

struct ValidityVtable { // GUESS: validity method table
    void* unknown_00;
    Byte (EU5_ABI *isValid)(Validity* self); // +0x08 GUESS: checks object validity
};

struct Validity { // GUESS: validity interface
    ValidityVtable* vtable; // +0x00 GUESS: virtual method table
};

struct Government { // GUESS: opaque government component
    Byte unknown_00;
};

struct Country { // GUESS: resolved country
    Byte pad00[8];
    Validity validity; // +0x08 GUESS: country validity interface
    Byte pad10[0x33e0 - 0x10];
    Government government; // +0x33e0 GUESS: country government
};

struct NameEntry { // GUESS: short or external name
    union {
        const char* external; // +0x00 GUESS: external text pointer
        char inlineText[16]; // +0x00 GUESS: inline name storage
    };
};

struct NameTable { // GUESS: shared name registry
    Byte pad00[0x68];
    NameEntry** entries; // +0x68 GUESS: indexed names
    unsigned unknown_70;
    int count; // +0x74 GUESS: entry count
    Byte pad78[8];
    unsigned lockState; // +0x80 GUESS: reader count and exclusion bit
};

struct DiagnosticMessage { // GUESS: formatted diagnostic
    char buffer[512]; // +0x00 GUESS: message text
    int length; // +0x200 GUESS: capped format result
};

struct StringView { // GUESS: diagnostic text view
    const char* text; // +0x00 GUESS: message pointer
    unsigned length; // +0x08 GUESS: measured text length
    Byte flags; // +0x0c GUESS: view flags
};

union ScratchBuffer { // GUESS: shared stack storage
    Id id; // +0x00 GUESS: country or character ID
    DiagnosticMessage message; // +0x00 GUESS: diagnostic storage
};

extern "C" NameEntry gDefaultNameEntry; // GUESS: default name entry
extern "C" NameTable* gNameTable; // GUESS: shared name table
extern "C" Government* gFallbackGovernment; // GUESS: government used after failed recheck
extern "C" const char kInvalidCountryFormat[]; // GUESS: invalid country message format
extern "C" EU5_ABI Country* Country_ResolveById(Id* countryId); // GUESS: resolves a country ID
extern "C" EU5_ABI void ChooseRulerOrHeirCharacter(Government* government, Id* outCharacterId); // GUESS: selects a character ID
extern "C" EU5_ABI int FormatString(char* buffer, unsigned capacity, const char* format, const char* name); // GUESS: formats a diagnostic with the link name
extern "C" EU5_ABI unsigned MeasureString(const char* text); // GUESS: measures message length
extern "C" EU5_ABI void ReportLinkError(StringView* view, Byte* diagnostic, unsigned severity); // GUESS: reports a diagnostic
extern "C" EU5_ABI ScopeValue* RulerOrHeirIfRegentLink_Evaluate(CRulerOrHeirIfRegentLink* link, ScopeValue* out, LinkContext* context); // GUESS: evaluates the character link
