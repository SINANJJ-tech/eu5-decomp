#pragma once
#include "../common/abi.h"

struct TradeObject; // GUESS: trade object resolved from command handle

struct TradeObjectVtable { // GUESS: virtual function table for trade object
    void* unknown_00; // +0x00
    bool (EU5_ABI* isValid)(TradeObject* self); // +0x08 GUESS: checks whether trade object is valid
};

struct TradeObject { // GUESS: trade object resolved from command handle
    TradeObjectVtable* vtable; // +0x00 GUESS: virtual function table pointer
    char pad0[8]; // +0x08
    int contextHandle; // +0x10 GUESS: handle used to resolve execution context
};

struct CMergeSpecificTradesCommand {
    char pad0[0x20]; // +0x00
    int sourceTradeHandle; // +0x20 GUESS: handle for first trade
    int targetTradeHandle; // +0x24 GUESS: handle for second trade
};

struct CommandParam; // GUESS: additional command parameter

extern "C" EU5_ABI TradeObject* ResolveTradeObject(void* tradeHandle); // GUESS: resolves trade object from handle
extern "C" EU5_ABI void* Country_ResolveById(void* contextHandle); // GUESS: resolves execution context from handle
extern "C" EU5_ABI unsigned int ExecuteMergeTrades(void* context, TradeObject* targetTrade, CommandParam* param); // GUESS: executes merge of specific trades

extern "C" EU5_ABI unsigned int MergeSpecificTradesCommand_Execute(CMergeSpecificTradesCommand* self, CommandParam* param); // GUESS: validates both trades and executes merge command
