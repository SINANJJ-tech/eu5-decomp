#pragma once
#include "../common/abi.h"

struct TradeParameter { // GUESS: named parameter descriptor
    const char* name; // +0x00 // GUESS: parameter name string
    unsigned int length; // +0x08 // GUESS: parameter name length
    unsigned char flag; // +0x0C // GUESS: parameter flag byte
    unsigned char pad_0x0D[3];
};

struct CCreateTradeEffect {
    unsigned char pad_0x00[0x40];
    unsigned char fromStorage; // +0x40 // GUESS: source parameter storage
    unsigned char pad_0x41[0x87];
    unsigned char toStorage; // +0xC8 // GUESS: destination parameter storage
    unsigned char pad_0xC9[0x87];
    unsigned char merchantStorage; // +0x150 // GUESS: merchant parameter storage
    unsigned char pad_0x151[0x87];
    unsigned char goodsStorage; // +0x1D8 // GUESS: goods parameter storage
};

struct CreateTradeEffectFrame { // GUESS: stack frame holding parameter descriptors
    unsigned char pad_0x00[0x20];
    TradeParameter goods; // +0x20 // GUESS: goods parameter descriptor
    TradeParameter merchant; // +0x30 // GUESS: merchant parameter descriptor
    TradeParameter to; // +0x40 // GUESS: destination parameter descriptor
    TradeParameter from; // +0x50 // GUESS: source parameter descriptor
};

extern "C" EU5_ABI unsigned int BindEffectParameter(unsigned char* storage, CCreateTradeEffect* owner, TradeParameter* parameter); // GUESS: binds a trade effect parameter
extern "C" const char kTradeParamFrom[]; // GUESS: source parameter name
extern "C" const char kTradeParamTo[]; // GUESS: destination parameter name
extern "C" const char kTradeParamMerchant[]; // GUESS: merchant parameter name
extern "C" const char kTradeParamGoods[]; // GUESS: goods parameter name

extern "C" EU5_ABI unsigned int CreateTradeEffect_BindParameters(CCreateTradeEffect* self); // GUESS: binds all four trade effect parameters
