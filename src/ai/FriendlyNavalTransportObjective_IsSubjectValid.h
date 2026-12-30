#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(int) == 4);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);

struct CFriendlyNavalTransportObjective;

enum class SubjectVariantTag : unsigned char { // GUESS: 3-state tag for objective subject
    ActiveHandle = 0, // GUESS: subject holds an active handle
    InactiveOne = 1, // GUESS: first inactive subject state
    InactiveTwo = 2 // GUESS: second inactive subject state
};

struct HandleId { // GUESS: 32-bit object handle
    unsigned int value; // +0x00, GUESS: raw handle value
};

static_assert(sizeof(HandleId) == 4);
static_assert(__builtin_offsetof(HandleId, value) == 0x00);

struct ObjectiveSubject { // GUESS: subject descriptor for transport objective
    unsigned char pad_000[0x158];
    HandleId handleId; // +0x158, GUESS: handle resolved when active
    SubjectVariantTag variantTag; // +0x15C, GUESS: discriminator for subject state
};

static_assert(__builtin_offsetof(ObjectiveSubject, handleId) == 0x158);
static_assert(__builtin_offsetof(ObjectiveSubject, variantTag) == 0x15C);

struct ResolvedObject { // GUESS: object resolved from subject handle
    unsigned char pad_000[0x944];
    int unknown_944; // +0x944
    unsigned char pad_948[0xFE];
    unsigned char unknown_a46; // +0xA46
};

static_assert(__builtin_offsetof(ResolvedObject, unknown_944) == 0x944);
static_assert(__builtin_offsetof(ResolvedObject, unknown_a46) == 0xA46);

extern "C" EU5_ABI ResolvedObject* Unit_ResolveById(HandleId* handle); // GUESS: resolves handle to object
extern "C" EU5_ABI void AbortOnInvalidTag(); // GUESS: handles invalid subject variant tag

extern "C" EU5_ABI bool FriendlyNavalTransportObjective_IsSubjectValid( // GUESS: checks if objective subject is valid
    const CFriendlyNavalTransportObjective* self,
    const void* unusedParam,
    const void* context,
    const ObjectiveSubject* subject);
