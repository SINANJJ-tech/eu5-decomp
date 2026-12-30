#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using i32 = int;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(i64) == 8);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

constexpr u32 kOwnerDirtyMask = 0x7FFFU; // GUESS: owner state invalidation mask

struct ReligiousFocus; // GUESS: religious focus entry

struct CountryHandle { // GUESS: target country reference handle
    u8 unknown_00[0x08]; // +0x00
};
static_assert(sizeof(CountryHandle) == 0x08);

struct CRemoveFromReligiousFocusQueueCommand {
    u8 pad_00[0x08];             // +0x00
    CountryHandle countryRef;    // +0x08 // GUESS: target country handle
    const ReligiousFocus* focus; // +0x10 // GUESS: religious focus to remove
};
static_assert(__builtin_offsetof(CRemoveFromReligiousFocusQueueCommand, countryRef) == 0x08);
static_assert(__builtin_offsetof(CRemoveFromReligiousFocusQueueCommand, focus) == 0x10);
static_assert(sizeof(CRemoveFromReligiousFocusQueueCommand) == 0x18);

struct ReligiousFocusQueue { // GUESS: dynamic array of queued religious focuses
    const ReligiousFocus** data; // +0x00 // GUESS: element buffer
    u8 pad_08[0x04];             // +0x08
    i32 count;                   // +0x0C // GUESS: active element count
};
static_assert(__builtin_offsetof(ReligiousFocusQueue, data) == 0x00);
static_assert(__builtin_offsetof(ReligiousFocusQueue, count) == 0x0C);
static_assert(sizeof(ReligiousFocusQueue) == 0x10);

struct ReligiousFocusOwner { // GUESS: country religious focus state
    u8 pad_0000[0x4AF0];            // +0x0000
    ReligiousFocusQueue focusQueue; // +0x4AF0 // GUESS: queued religious focuses
    u8 pad_4B00[0x18];              // +0x4B00
    u64 activeFocusProgress;        // +0x4B18 // GUESS: active focus progress state
};
static_assert(__builtin_offsetof(ReligiousFocusOwner, focusQueue) == 0x4AF0);
static_assert(__builtin_offsetof(ReligiousFocusOwner, focusQueue) +
              __builtin_offsetof(ReligiousFocusQueue, data) == 0x4AF0);
static_assert(__builtin_offsetof(ReligiousFocusOwner, focusQueue) +
              __builtin_offsetof(ReligiousFocusQueue, count) == 0x4AFC);
static_assert(__builtin_offsetof(ReligiousFocusOwner, activeFocusProgress) == 0x4B18);
static_assert(sizeof(ReligiousFocusOwner) == 0x4B20);

extern "C" EU5_ABI ReligiousFocusOwner* Country_ResolveById2(CountryHandle* handle); // GUESS: resolves country handle to focus owner
extern "C" EU5_ABI void UpdateTargetEntity(ReligiousFocusOwner* owner, u32 dirtyMask); // GUESS: marks owner state dirty after queue update

extern "C" EU5_ABI void RemoveFromReligiousFocusQueueCommand_Execute(CRemoveFromReligiousFocusQueueCommand* command); // GUESS: removes a focus from the owner's queue
