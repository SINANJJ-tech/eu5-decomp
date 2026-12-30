#pragma once
#include "../common/abi.h"

struct CSetCharacterAsDesignedHeirEffect;

struct TargetBindingSubobject { // GUESS: embedded target binding helper state
    alignas(8) unsigned char unknown_00[8]; // +0x00
};

struct TargetKeyView { // GUESS: string key descriptor for binding lookup
    const char* data; // +0x00 GUESS: pointer to key string
    unsigned int length; // +0x08 GUESS: byte length of key string
    unsigned char flag; // +0x0C GUESS: mode or ownership flag
    unsigned char pad_0d[3]; // +0x0D
};

struct TargetObject; // GUESS: polymorphic target object

using TargetValidateFn = unsigned char (EU5_ABI *)(TargetObject* self); // GUESS: target validity predicate

struct TargetVTable { // GUESS: virtual table for target object
    TargetValidateFn isValid; // +0x00 GUESS: returns nonzero if target is valid
};

struct TargetObject { // GUESS: polymorphic target object
    const TargetVTable* vtable; // +0x00 GUESS: virtual table pointer
};

struct CSetCharacterAsDesignedHeirEffect {
    unsigned char pad_00[0x40]; // +0x00
    TargetBindingSubobject targetBinding; // +0x40 GUESS: embedded target binding subobject
    unsigned char pad_48[0x88]; // +0x48
    unsigned int targetNameHeapLength; // +0xD0 GUESS: heap-mode string length of target name
    unsigned char pad_d4[0x03]; // +0xD4
    unsigned char targetNameSsoTag; // +0xD7 GUESS: SSO tag byte for target name
    TargetObject* targetObject; // +0xD8 GUESS: resolved polymorphic target object
};

static_assert(sizeof(void*) == 8);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(TargetKeyView) == 0x10);
static_assert(__builtin_offsetof(TargetKeyView, data) == 0x00);
static_assert(__builtin_offsetof(TargetKeyView, length) == 0x08);
static_assert(__builtin_offsetof(TargetKeyView, flag) == 0x0C);
static_assert(sizeof(TargetVTable) == 0x08);
static_assert(__builtin_offsetof(TargetVTable, isValid) == 0x00);
static_assert(sizeof(TargetObject) == 0x08);
static_assert(__builtin_offsetof(TargetObject, vtable) == 0x00);
static_assert(sizeof(CSetCharacterAsDesignedHeirEffect) == 0xE0);
static_assert(__builtin_offsetof(CSetCharacterAsDesignedHeirEffect, targetBinding) == 0x40);
static_assert(__builtin_offsetof(CSetCharacterAsDesignedHeirEffect, targetNameHeapLength) == 0xD0);
static_assert(__builtin_offsetof(CSetCharacterAsDesignedHeirEffect, targetNameSsoTag) == 0xD7);
static_assert(__builtin_offsetof(CSetCharacterAsDesignedHeirEffect, targetObject) == 0xD8);

extern "C" const char kTargetLabel[]; // GUESS: static key name string for target binding
extern "C" EU5_ABI unsigned int BindEffectParameter(
    TargetBindingSubobject* binding,
    CSetCharacterAsDesignedHeirEffect* owner,
    TargetKeyView* key); // GUESS: binds target key and returns status

extern "C" EU5_ABI unsigned int SetCharacterAsDesignedHeirEffect_Validate(
    CSetCharacterAsDesignedHeirEffect* self); // GUESS: binds and validates effect target
