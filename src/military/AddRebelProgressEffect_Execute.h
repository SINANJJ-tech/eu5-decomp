#pragma once
#include "../common/abi.h"

struct EffectSource { // GUESS: tagged source descriptor
    unsigned short kind; // +0x00 // GUESS: source kind tag
    unsigned char pad_0x02[6];
    int id; // +0x08 // GUESS: rebel identifier
};

struct EffectContext { // GUESS: effect execution context
    EffectSource* source; // +0x00 // GUESS: source descriptor pointer
    unsigned char pad_0x08[0x20];
    void* payload; // +0x28 // GUESS: context payload pointer
};

struct EffectObject { // GUESS: opaque effect object subobject
    unsigned char unknown_0x00[0x30]; // +0x00
};

struct EffectTarget { // GUESS: opaque effect target subobject
    unsigned char unknown_0x00[0x20]; // +0x00
};

struct CAddRebelProgressEffect {
    unsigned char pad_0x00[0x10];
    EffectObject object; // +0x10 // GUESS: effect object subobject
    EffectTarget target; // +0x40 // GUESS: effect target subobject
};

struct Rebel { // GUESS: rebel object
    unsigned char pad_0x00[0x198];
    unsigned long long total; // +0x198 // GUESS: accumulated rebel progress
};

struct AddRebelProgressFrame { // GUESS: stack frame for progress evaluation
    unsigned char pad_0x00[0x20];
    EffectObject* fifthArg; // +0x20 // GUESS: forwarded effect object pointer
    unsigned char pad_0x28[0x0C];
    int selectedId; // +0x34 // GUESS: resolved rebel identifier
    unsigned long long produced; // +0x38 // GUESS: computed progress delta
};

extern "C" EU5_ABI Rebel* Rebel_ResolveById2(int* rebelId); // GUESS: looks up a rebel by id
extern "C" EU5_ABI void ValueExpression_Evaluate(EffectTarget* target, unsigned long long* outProduced, EffectContext* context, void* payload, EffectObject* object); // GUESS: computes the rebel progress delta

extern "C" EU5_ABI void AddRebelProgressEffect_Execute(CAddRebelProgressEffect* effect, EffectContext* context); // GUESS: executes the add rebel progress effect
