#pragma once
#include "../common/abi.h"

constexpr unsigned int kUnknownToken354E = 0x354Eu;
constexpr unsigned int kUnknownToken354F = 0x354Fu;
constexpr unsigned int kUnknownToken3E34 = 0x3E34u;

struct StreamContext { // GUESS: opaque archive or serialization stream context
    unsigned char unknown00[1];
};

struct Member3E34 { // GUESS: 8-byte-aligned member at +0x18
    alignas(8) unsigned char unknown00[8];
};

struct CFriendlyNavalTransportObjective {
    unsigned char pad00[0x10];
    unsigned short member354E; // +0x10 GUESS: 16-bit member matched by token 0x354E
    unsigned short member354F; // +0x12 GUESS: 16-bit member matched by token 0x354F
    unsigned char pad14[0x04];
    Member3E34 member3E34; // +0x18 GUESS: member matched by token 0x3E34
};

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(void*) == 8);
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, member354E) == 0x10);
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, member354F) == 0x12);
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, member3E34) == 0x18);

extern "C" EU5_ABI void TransferU16Member(StreamContext* context, unsigned short* member); // GUESS: transfers a 16-bit member through the stream context
extern "C" EU5_ABI void TransferMember3E34(StreamContext* context, Member3E34* member); // GUESS: transfers the +0x18 member through the stream context

extern "C" EU5_ABI bool FriendlyNavalTransportObjective_TransferMember(
    CFriendlyNavalTransportObjective* objective,
    StreamContext* context,
    unsigned int memberToken); // GUESS: dispatches a member token to its stream transfer helper
