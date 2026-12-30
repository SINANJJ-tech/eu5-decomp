#pragma once
#include "../common/abi.h"

struct CCreateNewAmbitionCommand
{
    char pad00[0x20];
    char payload[0xA8]; // +0x20 // GUESS: ambition parameters forwarded to helpers
    void* manager;      // +0xC8 // GUESS: owner or manager object pointer
};

static_assert(__builtin_offsetof(CCreateNewAmbitionCommand, payload) == 0x20, "offset of payload");
static_assert(__builtin_offsetof(CCreateNewAmbitionCommand, manager) == 0xC8, "offset of manager");

extern "C" bool EU5_ABI CanCreateAmbition(void* manager, bool mode, void* subObject, void* payload, void* target); // GUESS: validates whether the ambition can be created
extern "C" unsigned int EU5_ABI CreateAmbition(void* manager, void* payload, bool flag, void* target); // GUESS: creates the ambition and returns a status value

extern "C" unsigned int EU5_ABI CreateNewAmbitionCommand_Execute(CCreateNewAmbitionCommand* self, void* target); // GUESS: validates and executes the ambition creation command
