#pragma once
#include "../common/abi.h"

struct CMostPowerfulMerchantLink;

union LinkResultCode { // GUESS: 32-bit result header with 16-bit scope tag in low half
    unsigned int full; // +0x00 // GUESS: full 32-bit value cleared on entry
    unsigned short tag; // +0x00 // GUESS: 16-bit scope tag written on match
};

struct LinkResult { // GUESS: output scope value written by the link evaluator
    LinkResultCode code; // +0x00 // GUESS: scope tag header
    unsigned int pad0;
    unsigned long long value; // +0x08 // GUESS: resolved object identifier
};

struct ScopeDescriptor { // GUESS: input scope descriptor
    unsigned short tag; // +0x00 // GUESS: input scope type tag
    unsigned char pad0[6];
    unsigned int value; // +0x08 // GUESS: input scope identifier
};

struct MerchantMarket; // GUESS: market object resolved from descriptor

struct MerchantMarketVtable { // GUESS: vtable for MerchantMarket
    void* unknown_0x00; // +0x00
    bool (EU5_ABI *isValid)(MerchantMarket* self); // +0x08 // GUESS: checks whether the market object is valid
};

struct MerchantMarket {
    MerchantMarketVtable* vtable; // +0x00 // GUESS: pointer to virtual function table
    unsigned char pad0[0xA0E0];
    char** merchantList; // +0xA0E8 // GUESS: pointer to array of ranked merchant entries
    unsigned char pad1[4];
    unsigned int merchantCount; // +0xA0F4 // GUESS: number of merchants in the market
};

struct MerchantCountry { // GUESS: resolved merchant owner object
    unsigned char pad0[0x10];
    unsigned int ownerId; // +0x10 // GUESS: 32-bit owner identifier
};

extern "C" EU5_ABI MerchantMarket* LookupMerchantMarket(int* marketId); // GUESS: looks up a market by identifier
extern "C" EU5_ABI MerchantCountry* Country_ResolveById(void* merchantEntryData); // GUESS: resolves the country of a merchant

extern "C" EU5_ABI unsigned long long MostPowerfulMerchantLink_Evaluate(CMostPowerfulMerchantLink*, LinkResult* result, ScopeDescriptor** descriptorHolder); // GUESS: resolves the most powerful merchant owner for the input market scope
