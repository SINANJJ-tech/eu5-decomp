#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Amount = unsigned long long;

struct Scope { // GUESS: script scope value
    union {
        unsigned header; // +0x00 GUESS: combined kind and flags word
        unsigned short kind; // +0x00 GUESS: scope type tag
    };
    unsigned padding; // +0x04
    Amount value; // +0x08 GUESS: scope numeric or id payload
};

struct Country; // GUESS: country object
struct PopType; // GUESS: population type object

struct PopTypeVTable { // GUESS: virtual table for population type
    Byte (EU5_ABI *isValid)(PopType*); // +0x00 GUESS: returns nonzero if pop type is valid
};

struct PopType { // GUESS: population type object
    PopTypeVTable* vtable; // +0x00 GUESS: virtual table pointer
};

struct LinkArgument { // GUESS: link argument wrapper
    void* unknown_00; // +0x00
    PopType* type; // +0x08 GUESS: requested population type
};

struct DiagnosticContext { // GUESS: diagnostic reporting state
    Byte unknown_00[8]; // +0x00
    Byte suppressed; // +0x08 GUESS: nonzero when diagnostics are suppressed
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope
    Byte unknown_08[24]; // +0x08
    Byte quiet; // +0x20 GUESS: nonzero when error reporting is muted
    Byte padding[7]; // +0x21
    LinkArgument* argument; // +0x28 GUESS: link argument
    DiagnosticContext diagnostics; // +0x30 GUESS: diagnostic reporting state
};

struct DiagnosticMessage { // GUESS: stack buffer for diagnostic message
    char text[512]; // +0x00 GUESS: null-terminated message text
    unsigned length; // +0x200 GUESS: message byte length
};

struct TextView { // GUESS: string view for diagnostic reporting
    const char* data; // +0x00 GUESS: pointer to message text
    unsigned size; // +0x08 GUESS: byte length
    Byte flags; // +0x0c GUESS: view flags
};

struct NumPopTypeInCountryLink;

extern "C" EU5_ABI Country* Country_ResolveById(unsigned* id); // GUESS: resolves country from scope id
extern "C" EU5_ABI void CountPopTypeInCountry(Country* country, Amount* outAmount, PopType* type); // GUESS: computes population count for a pop type in a country
extern "C" const char kInvalidPopTypeMessage[]; // GUESS: diagnostic message for an invalid pop type
extern "C" EU5_ABI unsigned MeasureString(const char* text); // GUESS: returns length of a null-terminated string
extern "C" EU5_ABI void ReportLinkError(TextView* message, DiagnosticContext* context, unsigned severity); // GUESS: reports a script diagnostic message

extern "C" EU5_ABI Scope* NumPopTypeInCountryLink_Evaluate(NumPopTypeInCountryLink*, Scope* out, Context* context); // GUESS: evaluates population count for a pop type in current country
