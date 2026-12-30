#pragma once
#include "../common/abi.h"

struct VirtualBaseTable { // GUESS: virtual base offset table
    unsigned char pad00[4];  // +0x00
    int baseOffset;          // +0x04 // GUESS: byte offset from vbptr to target subobject
};

struct PolicyTargetWrapper { // GUESS: wrapper containing a virtual base table pointer
    unsigned char pad00[8];     // +0x00
    VirtualBaseTable* vbTable;  // +0x08 // GUESS: pointer to virtual base offset table
};

struct SerializableSubobjectVTable { // GUESS: virtual table for serializable subobject
    void* slot0;                                           // +0x00 // GUESS: unused virtual slot
    void (EU5_ABI *serialize)(void* self, void* context);  // +0x08 // GUESS: serializes subobject into context
};

struct SerializableSubobject { // GUESS: polymorphic subobject located via virtual base offset
    SerializableSubobjectVTable* vtable;  // +0x00 // GUESS: virtual function table pointer
};

struct CSetGoodsExportTradePolicyCommand {
    unsigned char pad00[0x20];   // +0x00
    unsigned int countryId;      // +0x20 // GUESS: country identifier
    unsigned char pad24[4];      // +0x24
    PolicyTargetWrapper* goods; // +0x28 // GUESS: goods object
    unsigned char modifier[1]; // +0x30 // GUESS: embedded policy modifier
};

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* context, unsigned int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI void Stream_WriteSubObject(void* context, void* data); // GUESS: serializes embedded policy data

extern "C" EU5_ABI unsigned long long SetGoodsExportTradePolicyCommand_Serialize(CSetGoodsExportTradePolicyCommand* command, void* context); // GUESS: saves the object
