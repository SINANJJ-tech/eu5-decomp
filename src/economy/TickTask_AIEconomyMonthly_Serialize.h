#pragma once
#include "../common/abi.h"

struct EconomyTaskElement; // GUESS: entry stored in the monthly AI economy tick task
struct SerializerContext;  // GUESS: text or token serializer state

struct EconomyTaskElementVTable { // GUESS: virtual method table for economy task elements
    void* unknown_00;                                                         // +0x00
    void (EU5_ABI* serialize)(EconomyTaskElement*, SerializerContext*);       // +0x08 GUESS: serializes this element
};

struct EconomyTaskElement { // GUESS: entry stored in the monthly AI economy tick task
    EconomyTaskElementVTable* vtable; // +0x00 GUESS: virtual method table pointer
    void* unknown_08;                 // +0x08
    void* unknown_10;                 // +0x10
};

struct SerializerContext { // GUESS: text or token serializer state
    void* pad_00[3];
    int nestingDepth; // +0x18 GUESS: block nesting depth counter
};

struct CTickTask_AIEconomyMonthly {
    void* pad_00[11];
    EconomyTaskElement* pendingTrades; // +0x58 // GUESS: pointer to the pending trades
    char pad_60[4];
    int pendingTradeCount;             // +0x64 // GUESS: number of pending trades
};

enum SerializerToken : unsigned int { // GUESS: serializer control token identifiers
    kAssignToken = 1u,          // GUESS: field assignment token
    kOpenBlockToken = 3u,       // GUESS: begin block token
    kCloseBlockToken = 4u,      // GUESS: end block token
    kEndEntryToken = 0x10u,     // GUESS: end field token
    kSeparatorToken = 0x12u,    // GUESS: element separator token
    kPendingTradesToken = 0x390Eu, // "pending_trades" in the game's token table
};

static_assert(sizeof(void*) == 8);
static_assert(sizeof(EconomyTaskElement) == sizeof(void*) * 3);
static_assert(__builtin_offsetof(EconomyTaskElementVTable, serialize) == sizeof(void*));
static_assert(__builtin_offsetof(CTickTask_AIEconomyMonthly, pendingTrades) == sizeof(void*) * 11);
static_assert(__builtin_offsetof(CTickTask_AIEconomyMonthly, pendingTradeCount) == sizeof(void*) * 11 + sizeof(EconomyTaskElement*) + 4);
static_assert(__builtin_offsetof(SerializerContext, nestingDepth) == sizeof(void*) * 3);

extern "C" EU5_ABI void Serializer_BeginField(SerializerContext* context);                     // GUESS: starts a new serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerContext* context, unsigned int token); // GUESS: writes a token

extern "C" EU5_ABI void TickTask_AIEconomyMonthly_Serialize(
    CTickTask_AIEconomyMonthly* self,
    SerializerContext* context); // GUESS: serializes all elements of the monthly AI economy tick task
