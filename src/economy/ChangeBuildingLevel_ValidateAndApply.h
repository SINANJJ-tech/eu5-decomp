#pragma once
#include "../common/abi.h"

struct BuildingLevelInner; // GUESS: embedded subobject with virtual validation check

using InnerCheckFn = unsigned char (EU5_ABI *)(BuildingLevelInner* self); // GUESS: virtual check determining whether owner validation runs

struct BuildingLevelInnerVTable { // GUESS: virtual method table for BuildingLevelInner
    unsigned char pad00[0x30];
    InnerCheckFn shouldValidate; // +0x30 // GUESS: returns non-zero when owner validation is required
};

struct BuildingLevelInner { // GUESS: embedded subobject at offset 0x188
    BuildingLevelInnerVTable* vptr; // +0x00 // GUESS: virtual table pointer
};

struct ShortStringBuffer { // GUESS: small-string buffer returned by context lookup
    void* heapData; // +0x00 // GUESS: pointer to external data when long flag is set
    unsigned int length; // +0x08 // GUESS: length when long flag is set
    unsigned char pad0C[3];
    unsigned char flagsAndLength; // +0x0F // GUESS: high bit selects heap mode, low nibble holds inline length
};

struct StringView { // GUESS: string slice passed to validation, logging, and apply helpers
    const char* data; // +0x00 // GUESS: pointer to character data
    unsigned int length; // +0x08 // GUESS: length of the string
    unsigned char flags; // +0x0C // GUESS: zero-initialized flag byte
    char pad0D[3];
};

struct ValidationParams { // GUESS: resolved buffer pointer and length passed to owner validation
    void* data; // +0x00 // GUESS: pointer to string data
    unsigned int length; // +0x08 // GUESS: length of string data
    unsigned char flags; // +0x0C // GUESS: zero-initialized flag byte
    char pad0D[3];
};

struct CChangeBuildingLevel {
    char pad00[8];
    char contextSource[8]; // +0x08 // GUESS: source handle passed to context lookup
    char validationContext[0x30]; // +0x10 // GUESS: context block passed to owner validation
    char applyTarget[0x148]; // +0x40 // GUESS: target subobject passed to apply helper
    BuildingLevelInner inner; // +0x188 // GUESS: embedded subobject controlling validation
    unsigned char skippedValidation; // +0x190 // GUESS: set to 1 when validation is bypassed
};

extern "C" ShortStringBuffer* EU5_ABI SourceRef_ResolveName(void* source); // GUESS: retrieves the short-string buffer for validation
extern "C" unsigned char EU5_ABI EffectField_Validate(BuildingLevelInner* inner, const StringView* key, const ValidationParams* params, void* validationContext); // GUESS: validates the owner parameter
extern "C" void EU5_ABI ReportEffectError(CChangeBuildingLevel* self, const StringView* message); // GUESS: logs a failure message when validation fails
extern "C" unsigned char EU5_ABI BindEffectParameter(void* applyTarget, CChangeBuildingLevel* self, const StringView* key); // GUESS: applies the building level change

extern "C" const char kOwnerKey[]; // GUESS: key string for owner validation
extern "C" const char kValidationErrorText[]; // GUESS: failure message string logged on validation error
extern "C" const char kBuildingKey[]; // GUESS: key string for building level application

extern "C" unsigned char EU5_ABI ChangeBuildingLevel_ValidateAndApply(CChangeBuildingLevel* self); // GUESS: validates owner context and applies the building level change
