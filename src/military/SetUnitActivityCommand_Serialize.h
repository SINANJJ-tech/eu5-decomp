#pragma once
#include "../common/abi.h"

struct NestedActivityState { // GUESS: nested unit activity payload
    int unknown_0x00; // +0x00
    int unknown_0x04; // +0x04
    unsigned short unknown_0x08; // +0x08
    unsigned short pad_0x0A;
};

struct CSetUnitActivityCommand {
    char pad_0x00[0x20];
    int state; // +0x20 // GUESS: unit activity state identifier
    NestedActivityState nested; // +0x24 // GUESS: nested activity state
};

struct ActivityContext { // GUESS: serialization context with nesting depth
    char pad_0x00[0x18];
    int depth; // +0x18 // GUESS: block nesting depth counter
};

extern "C" EU5_ABI void Serializer_BeginField(ActivityContext* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(ActivityContext* context, unsigned int token); // GUESS: writes a serialization token
extern "C" EU5_ABI void Serializer_WriteUInt32(ActivityContext* context, int value); // GUESS: writes a signed integer value
extern "C" EU5_ABI void SerializeNestedActivityState(ActivityContext* context, NestedActivityState* nested); // GUESS: serializes the nested activity state

extern "C" EU5_ABI void SetUnitActivityCommand_Serialize(CSetUnitActivityCommand* command, ActivityContext* activity); // GUESS: serializes the set unit activity command
