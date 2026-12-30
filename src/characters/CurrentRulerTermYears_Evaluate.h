#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;

struct Scope { // GUESS: script scope entry
    unsigned short kind; // +0x00 GUESS: scope type tag
    Byte unknown_02[6];
    Id id; // +0x08 GUESS: referenced object identifier
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope pointer
};

struct Object; // GUESS: base validatable game object

struct ObjectVTable { // GUESS: virtual table for validatable object
    void* unknown_00;
    Byte (EU5_ABI *isValid)(Object*); // +0x08 GUESS: returns nonzero if object is valid
};

struct Object { // GUESS: base validatable game object
    ObjectVTable* vtable; // +0x00 GUESS: virtual method table pointer

    bool isValid() { return vtable->isValid(this) != 0; }
};

struct Government { // GUESS: country government subobject
    Byte unknown_00[0x118];
    Id rulerId; // +0x118 GUESS: current ruler identifier
};

struct Country { // GUESS: country game object
    Byte unknown_00[8];
    Object identity; // +0x08 GUESS: validity interface subobject
    Byte unknown_10[0x33e0 - 16];
    Government government; // +0x33e0 GUESS: government data subobject
};

struct Expression { // GUESS: script value expression
    Byte unknown_00;
};

struct CurrentRulerTermYears;

struct CurrentRulerTermYearsVTable { // GUESS: virtual table for CurrentRulerTermYears
    void* unknown_00;
    void* (EU5_ABI *getEnvironment)(CurrentRulerTermYears*); // +0x08 GUESS: returns expression evaluation environment
    void* unknown_10[35];
    int (EU5_ABI *getYears)(CurrentRulerTermYears*, Context*); // +0x128 GUESS: computes current ruler term in years
};

struct CurrentRulerTermYears {
    CurrentRulerTermYearsVTable* vtable; // +0x00 GUESS: virtual method table pointer
    Byte unknown_08[40];
    int comparison; // +0x30 GUESS: comparison operator code
    Byte padding_34[4];
    Expression threshold; // +0x38 GUESS: threshold expression to compare against
};

enum ComparisonOp : int { // GUESS: comparison operator codes
    kCompareEqual = 1, // GUESS: equality comparison
    kCompareGreater = 0x1d3, // GUESS: greater-than comparison
    kCompareLess = 0x1d4, // GUESS: less-than comparison
    kCompareGreaterOrEqual = 0x3cb, // GUESS: greater-or-equal comparison
    kCompareLessOrEqual = 0x3cc, // GUESS: less-or-equal comparison
    kCompareNotEqual = 0x55c, // GUESS: inequality comparison
    kCompareEqualAlt = 0x7e1 // GUESS: alternate equality comparison
};

extern "C" Country* EU5_ABI Country_ResolveById(Id* id); // GUESS: looks up a country by identifier
extern "C" Government* gFallbackGovernment; // GUESS: fallback government when country is invalid
extern "C" Object* EU5_ABI Character_ResolveById2(Id* id); // GUESS: looks up a ruler object by identifier
extern "C" int EU5_ABI EvaluateExpression(Expression* expression, Context* context, unsigned flags, void* environment); // GUESS: evaluates a threshold expression to an integer

extern "C" EU5_ABI unsigned CurrentRulerTermYears_Evaluate(CurrentRulerTermYears* self, Context* context); // GUESS: evaluates the current ruler term years trigger
