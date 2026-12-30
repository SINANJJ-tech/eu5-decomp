#pragma once
#include "../common/abi.h"

struct CDiplomaticActionCommandUIClickAction {
    unsigned char pad00[0x10];  // +0x00
    void* actionObject;         // +0x10 // GUESS: associated action object pointer
};

struct CastActionTarget { // GUESS: dynamically cast action wrapper
    unsigned char pad00[0x20];  // +0x00
    void* innerTarget;          // +0x20 // GUESS: inner target object pointer
};

struct ActionResult { // GUESS: 16-byte output result buffer
    char data[16];              // +0x00 // GUESS: raw output bytes
};

struct ActionHandle { // GUESS: 32-bit intermediate handle
    unsigned int value;         // +0x00 // GUESS: handle value
};

struct IntermediateResult { // GUESS: 24-byte intermediate result buffer
    char data[0x18];            // +0x00 // GUESS: raw intermediate bytes
};

extern "C" unsigned char gSourceTypeDescriptor; // GUESS: dynamic cast source type descriptor
extern "C" unsigned char gTargetTypeDescriptor; // GUESS: dynamic cast target type descriptor
extern "C" void* gGameState; // GUESS: global context pointer

extern "C" EU5_ABI void* DynamicCast(void* object, void* vfDelta, void* sourceType, void* targetType, int isReference); // GUESS: performs runtime dynamic cast
extern "C" EU5_ABI void ActionTarget_QueryIntermediate(void* target, IntermediateResult* outIntermediate); // GUESS: populates intermediate result from target
extern "C" EU5_ABI void GlobalContext_GetHandle(void* globalContext, ActionHandle* outHandle, unsigned char flag); // GUESS: retrieves handle from global context
extern "C" EU5_ABI unsigned long long Country_ResolveById(ActionHandle* handle); // GUESS: resolves handle to a 64-bit value
extern "C" EU5_ABI void IntermediateResult_Finalize(IntermediateResult* intermediate, ActionResult* output, unsigned long long resolvedValue); // GUESS: writes final output from intermediate and resolved value

extern "C" EU5_ABI unsigned long long DiplomaticActionCommandUIClickAction_BuildResult(CDiplomaticActionCommandUIClickAction* self, ActionResult* output); // GUESS: builds UI click action result into output buffer
