#pragma once
#include "../common/abi.h"

struct Scope { // GUESS: script scope value container
    union {
        unsigned int header; // +0x00 GUESS: full 32-bit scope header
        unsigned short kind; // +0x00 GUESS: scope type identifier
    };
    unsigned int pad_04; // +0x04
    unsigned long long value; // +0x08 GUESS: scope payload or fixed-point value
};

struct Statistics { // GUESS: country population statistics
    unsigned char unknown_00[0x5E0]; // +0x00
    long long total; // +0x5E0 GUESS: total population count
};

struct Country { // GUESS: country object
    unsigned char unknown_00[0x3348]; // +0x00
    Statistics* stats; // +0x3348 GUESS: pointer to population statistics
};

struct PopType; // GUESS: population type descriptor

struct PopTypeMethods { // GUESS: virtual table for population type
    unsigned char (EU5_ABI *isValid)(PopType* self); // +0x00 GUESS: returns nonzero if pop type is valid
};

struct PopType { // GUESS: population type object
    PopTypeMethods* methods; // +0x00 GUESS: virtual table pointer
};

struct LinkArgument { // GUESS: parsed argument for script link
    void* unknown_00; // +0x00
    PopType* type; // +0x08 GUESS: population type argument
};

struct DiagnosticContext { // GUESS: diagnostic reporting state
    unsigned char unknown_00[8]; // +0x00
    unsigned char suppressed; // +0x08 GUESS: nonzero when diagnostics are suppressed
};

struct LinkContext { // GUESS: evaluation context for script link
    Scope* current; // +0x00 GUESS: current input scope
    unsigned char unknown_08[24]; // +0x08
    unsigned char quiet; // +0x20 GUESS: nonzero to suppress error reporting
    unsigned char pad_21[7]; // +0x21
    LinkArgument* argument; // +0x28 GUESS: link argument pointer
    DiagnosticContext diagnostics; // +0x30 GUESS: diagnostic reporting state
};

struct ErrorMessage { // GUESS: stack buffer for diagnostic text
    char text[512]; // +0x00 GUESS: NUL-terminated message characters
    unsigned int length; // +0x200 GUESS: message character length
};

struct StringView { // GUESS: non-owning string slice
    const char* data; // +0x00 GUESS: pointer to string characters
    unsigned int size; // +0x08 GUESS: byte length of string
    unsigned char flags; // +0x0C GUESS: string view flags
};

struct CPercentagePopTypeInCountryLink;

union EvalScratch { // GUESS: stack scratch storage shared across branches
    unsigned int id; // +0x00 GUESS: country ID passed to resolver
    unsigned long long count; // +0x00 GUESS: pop type count output
    ErrorMessage message; // +0x00 GUESS: local error message buffer
};

extern "C" EU5_ABI Country* Country_ResolveById(unsigned int* countryId); // GUESS: resolves country pointer from ID
extern "C" EU5_ABI void CountPopTypeInCountry(
    Country* country, unsigned long long* outCount, PopType* popType); // GUESS: writes count of pop type in country
extern "C" Statistics* gDefaultStatistics; // GUESS: fallback statistics when country stats are null
extern "C" const char kInvalidPopTypeMessage[]; // GUESS: error text for invalid pop type
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: computes length of NUL-terminated string
extern "C" EU5_ABI void ReportLinkError(
    StringView* view, DiagnosticContext* diagnostics, unsigned int severity); // GUESS: reports diagnostic message

extern "C" EU5_ABI Scope* PercentagePopTypeInCountryLink_Evaluate(
    CPercentagePopTypeInCountryLink*, Scope* out, LinkContext* context); // GUESS: evaluates pop type share in country
