#pragma once
#include "../common/abi.h"

struct CDiplomaticActionCommandUIClickAction
{
    unsigned char pad00[0x09];
    unsigned char activeFlag;  // +0x09 // GUESS: state flag cleared before dispatch
    unsigned char pad0A;
    unsigned char pendingFlag; // +0x0B // GUESS: state flag cleared before dispatch
};

extern "C" unsigned char gSourceTypeDescriptor; // GUESS: source type identifier for interface lookup
extern "C" unsigned char gTargetTypeDescriptor; // GUESS: target type identifier for interface lookup

extern "C" void* EU5_ABI LookupHostInterface(void* host, unsigned int mode, void* sourceType, void* targetType, unsigned int flags); // GUESS: looks up or casts an interface on the host object
extern "C" void EU5_ABI DispatchClickAction(void* target, unsigned int code, void* userData); // GUESS: dispatches the UI click action to the resolved target

extern "C" unsigned int EU5_ABI DiplomaticActionCommandUIClickAction_Execute(CDiplomaticActionCommandUIClickAction* self, unsigned int code, void* userData); // GUESS: resolves the target from the host and dispatches a click action
