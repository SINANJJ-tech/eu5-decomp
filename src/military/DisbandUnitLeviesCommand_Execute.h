#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(int) == 4);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(long long) == 8);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct Unit; // GUESS: military unit object
struct SubUnitRefA; // GUESS: first object referenced by a subunit
struct SubUnitRefB; // GUESS: second object referenced by a subunit

struct UnitVTable { // GUESS: virtual method table for unit
    void* unknown_00;
    bool (EU5_ABI *isValid)(Unit* self); // +0x08 // GUESS: returns true if unit is valid
};

static_assert(__builtin_offsetof(UnitVTable, isValid) == 0x08);

struct SubUnitRefAVTable { // GUESS: virtual method table for first subunit reference
    void* unknown_00;
    bool (EU5_ABI *isValid)(SubUnitRefA* self); // +0x08 // GUESS: returns true if reference is valid
};

static_assert(__builtin_offsetof(SubUnitRefAVTable, isValid) == 0x08);

struct SubUnitRefBVTable { // GUESS: virtual method table for second subunit reference
    void* unknown_00;
    bool (EU5_ABI *check)(SubUnitRefB* self); // +0x08 // GUESS: predicate or hook invoked on fallback reference
};

static_assert(__builtin_offsetof(SubUnitRefBVTable, check) == 0x08);

struct SubUnitRefA { // GUESS: first object referenced by a subunit
    const SubUnitRefAVTable* vtable; // +0x00 // GUESS: virtual method table pointer
};

static_assert(__builtin_offsetof(SubUnitRefA, vtable) == 0x00);

struct SubUnitRefB { // GUESS: second object referenced by a subunit
    const SubUnitRefBVTable* vtable; // +0x00 // GUESS: virtual method table pointer
};

static_assert(__builtin_offsetof(SubUnitRefB, vtable) == 0x00);

struct SubUnit { // GUESS: subunit belonging to a unit
    unsigned char pad00[0x2C];
    unsigned int firstHandle; // +0x2C // GUESS: handle to first referenced object
    unsigned int secondHandle; // +0x30 // GUESS: handle to second referenced object
    unsigned char pad34[0x128];
    int levyId; // +0x15C // GUESS: nonzero levy identifier
};

static_assert(__builtin_offsetof(SubUnit, firstHandle) == 0x2C);
static_assert(__builtin_offsetof(SubUnit, secondHandle) == 0x30);
static_assert(__builtin_offsetof(SubUnit, levyId) == 0x15C);

struct Unit { // GUESS: military unit object
    const UnitVTable* vtable; // +0x00 // GUESS: virtual method table pointer
    unsigned char pad08[0x20];
    SubUnit** subUnitsData; // +0x28 // GUESS: pointer to subunit pointer array
    unsigned char pad30[0x04];
    int subUnitsCount; // +0x34 // GUESS: number of subunits in array
};

static_assert(__builtin_offsetof(Unit, vtable) == 0x00);
static_assert(__builtin_offsetof(Unit, subUnitsData) == 0x28);
static_assert(__builtin_offsetof(Unit, subUnitsCount) == 0x34);

struct CDisbandUnitLeviesCommand {
    unsigned char pad00[0x20];
    unsigned int unitHandle; // +0x20 // GUESS: handle to target unit
    unsigned char disbandFlag; // +0x24 // GUESS: flag forwarded to disband helper
};

static_assert(__builtin_offsetof(CDisbandUnitLeviesCommand, unitHandle) == 0x20);
static_assert(__builtin_offsetof(CDisbandUnitLeviesCommand, disbandFlag) == 0x24);

extern "C" EU5_ABI Unit* Unit_ResolveById(unsigned int* unitHandle); // GUESS: resolves unit object from handle
extern "C" EU5_ABI SubUnitRefA* ResolveFirstSubUnitRef(unsigned int* handle); // GUESS: resolves first subunit reference from handle
extern "C" EU5_ABI SubUnitRefB* TransformCommandResult(unsigned int* handle); // GUESS: resolves second subunit reference from handle
extern "C" EU5_ABI unsigned long long DisbandUnitLevies( // GUESS: disbands levies belonging to the unit
    Unit* unit,
    void* context,
    int unknown_param3,
    unsigned int unknown_param4,
    unsigned char disbandFlag);

extern "C" EU5_ABI unsigned long long DisbandUnitLeviesCommand_Execute( // GUESS: disbands unit levies if any subunit is a levy
    CDisbandUnitLeviesCommand* self,
    void* context);
