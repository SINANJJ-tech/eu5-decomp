#pragma once
#include "../common/abi.h"

struct ResolutionState; // GUESS: polymorphic resolution state object
struct ProposalContext; // GUESS: opaque serialization context
struct CommandPayload; // GUESS: embedded command header data
struct ResolutionInfo; // GUESS: extracted resolution string descriptor

using VirtualQueryFn = bool (EU5_ABI *)(ResolutionState* self); // GUESS: virtual predicate checking whether resolution state is active

struct ResolutionStateVTable { // GUESS: virtual method table for ResolutionState
    VirtualQueryFn query; // +0x00 // GUESS: returns true if state should be serialized
};

struct ResolutionState { // GUESS: polymorphic resolution state object
    ResolutionStateVTable* vtable; // +0x00 // GUESS: vtable pointer
    unsigned char pad08[0x10];
    unsigned long long dataOrPointer; // +0x18 // GUESS: heap pointer or inline buffer start
    unsigned int length; // +0x20 // GUESS: length when heap-allocated
    unsigned char pad24[3];
    unsigned char storageFlags; // +0x27 // GUESS: high bit selects heap storage, low nibble holds inline length
};

struct CommandPayload { // GUESS: embedded command header data
    unsigned char unknown_00;
};

struct CProposeResolutionCommand {
    unsigned char pad00[0x20];
    CommandPayload payload; // +0x20 // GUESS: base command payload
    unsigned char pad21[0xA7];
    ResolutionState* resolutionState; // +0xC8 // GUESS: optional resolution state pointer
};

struct ResolutionInfo { // GUESS: extracted resolution string descriptor
    unsigned long long pointer; // +0x00 // GUESS: address of string data
    unsigned int length; // +0x08 // GUESS: string length
    unsigned char flag; // +0x0C // GUESS: zeroed flag byte
    unsigned char pad0D[3];
};

extern "C" void EU5_ABI SerializeCommandPayload(ProposalContext* context, CommandPayload* payload); // GUESS: writes the command payload into the context
extern "C" void EU5_ABI Serializer_BeginField(ProposalContext* context); // GUESS: begins a new section in the proposal context
extern "C" void EU5_ABI Serializer_WriteToken(ProposalContext* context, unsigned long long code); // GUESS: writes a token code to the proposal context
extern "C" void EU5_ABI Writer_WriteString(ProposalContext* context, ResolutionInfo* info, unsigned long long count); // GUESS: writes a resolution descriptor to the proposal context

extern "C" void EU5_ABI ProposeResolutionCommand_Serialize(CProposeResolutionCommand* command, ProposalContext* context); // GUESS: serializes the propose-resolution command into the context
