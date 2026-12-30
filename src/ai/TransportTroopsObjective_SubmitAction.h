#pragma once
#include "../common/abi.h"

struct CTransportTroopsObjective {
    unsigned char pad00[0x10];
    unsigned short locationIndex; // +0x10 // GUESS: location index
};

struct LocationTable { // GUESS: global game state with the location table
    unsigned char pad00[0x150];
    void** entries; // +0x150 // GUESS: array of entry pointers
    unsigned int pad158;
    int count; // +0x15C // GUESS: number of valid entries in the table
};

struct TransportTroopsActionInfo { // GUESS: action descriptor passed to the submission helper
    const char* actionType; // +0x00 // GUESS: action type name string
    unsigned int actionCode; // +0x08 // GUESS: action code or string length
    unsigned char flag; // +0x0C // GUESS: zero-initialized flag byte
    unsigned char pad0D[3];
};

extern "C" LocationTable* gGameState; // GUESS: global game state
extern "C" void* gDefaultLocation; // GUESS: default location
extern "C" const char kTransportActionType[]; // GUESS: action type string
extern "C" const char kTransportLocationKey[]; // GUESS: location key string
extern "C" void EU5_ABI SubmitTransportTroopsAction(void* context, TransportTroopsActionInfo* info, void* flags, const char* locationKey, void** outSelected); // GUESS: submits the transport troops action

extern "C" unsigned long long EU5_ABI TransportTroopsObjective_SubmitAction(CTransportTroopsObjective* self, void* context); // GUESS: resolves the location and submits a transport troops action
