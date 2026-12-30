#pragma once
#include "../common/abi.h"

struct EffectDescriptor { // GUESS: tagged script value descriptor
    short tag; // +0x00 // GUESS: value type tag
    char pad_02[6];
    int value; // +0x08 // GUESS: integer target identifier
};

struct AddFoodArgs { // GUESS: arguments passed to the add food effect
    EffectDescriptor* descriptor; // +0x00 // GUESS: pointer to target descriptor
    char pad_08[0x20];
    unsigned long long unknown_28; // +0x28
};

struct CAddFoodEffect {
    char pad_00[0x10];
    char unknown_10[8]; // +0x10
    char pad_18[0x28];
    char unknown_40[8]; // +0x40
};

struct FoodTarget; // GUESS: target object storing food total and capacity

struct FoodTargetVTable { // GUESS: virtual table for food target object
    void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(FoodTarget* self); // +0x08 // GUESS: returns whether the target is valid
};

struct FoodTarget { // GUESS: target object storing food total and capacity
    const FoodTargetVTable* vtable; // +0x000 // GUESS: virtual table pointer
    char pad_008[0x8B0];
    long long total; // +0x8B8 // GUESS: current food amount
    long long cap; // +0x8C0 // GUESS: maximum food capacity
    char pad_8C8[0x3C];
    int status; // +0x904 // GUESS: status flag cleared when food changes
};

struct MessageBuffer { // GUESS: buffer shared between lookup id and formatted error text
    int value; // +0x00 // GUESS: target id storage aliased with buffer start
    char pad_04[0x1FC];
};

struct MessageFrame { // GUESS: formatted message buffer paired with its length
    MessageBuffer buffer; // +0x000 // GUESS: text buffer
    int length; // +0x200 // GUESS: formatted length
};

struct ErrorMessage { // GUESS: hashed error message descriptor
    char* text; // +0x00 // GUESS: pointer to formatted text buffer
    int hash; // +0x08 // GUESS: hash of the formatted text
    char flag; // +0x0C // GUESS: message flag
    char pad_0D[3];
};

static_assert(__builtin_offsetof(EffectDescriptor, value) == 0x08);
static_assert(__builtin_offsetof(AddFoodArgs, unknown_28) == 0x28);
static_assert(__builtin_offsetof(CAddFoodEffect, unknown_10) == 0x10);
static_assert(__builtin_offsetof(CAddFoodEffect, unknown_40) == 0x40);
static_assert(__builtin_offsetof(FoodTarget, total) == 0x8B8);
static_assert(__builtin_offsetof(FoodTarget, cap) == 0x8C0);
static_assert(__builtin_offsetof(FoodTarget, status) == 0x904);
static_assert(__builtin_offsetof(FoodTargetVTable, isValid) == 0x08);
static_assert(sizeof(MessageBuffer) == 0x200);
static_assert(__builtin_offsetof(MessageFrame, length) == 0x200);
static_assert(__builtin_offsetof(ErrorMessage, hash) == 0x08);
static_assert(__builtin_offsetof(ErrorMessage, flag) == 0x0C);

enum AddFoodTag : short { // GUESS: descriptor tag constants
    kTagFoodTarget = 9 // GUESS: valid food target tag
};

enum AddFoodConstants : int { // GUESS: buffer size and sentinel constants
    kInvalidTargetId = -1, // GUESS: sentinel id when descriptor tag does not match
    kBufferSize = 0x200, // GUESS: message buffer capacity in bytes
    kMaxMessageLength = 0x1FF // GUESS: maximum stored message length
};

extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for null target message
extern "C" const char kEffectName_AddFoodEffect[]; // GUESS: effect name passed to error formatter
extern "C" EU5_ABI FoodTarget* ResolveSharedObject(int* targetId); // GUESS: looks up a food target by id
extern "C" EU5_ABI void ValueExpression_Evaluate(void* unknown40, long long* outAmount, AddFoodArgs* args, unsigned long long unknown28, void* unknown10); // GUESS: evaluates the food amount to add
extern "C" EU5_ABI int FormatString(char* buffer, int size, const char* format, const char* arg); // GUESS: formats a message into a fixed buffer
extern "C" EU5_ABI int MeasureString(int* buffer); // GUESS: computes a hash of the message buffer
extern "C" EU5_ABI void ReportEffectError(CAddFoodEffect* self, ErrorMessage* message); // GUESS: reports an effect execution error

extern "C" EU5_ABI void AddFoodEffect_Execute(CAddFoodEffect* self, AddFoodArgs* args); // GUESS: executes the add food effect
