#pragma once
#include "../common/abi.h"

struct ServerInfoPayload; // GUESS: embedded server information payload

struct ServerInfoPayloadVTable { // GUESS: virtual method table for server information payload
    void* unknown_00; // +0x00
    void (EU5_ABI *serialize)(ServerInfoPayload* self, void* context); // +0x08, GUESS: writes payload contents to context
};

struct ServerInfoPayload { // GUESS: embedded server information payload
    const ServerInfoPayloadVTable* vtable; // +0x00, GUESS: virtual method table pointer
};

struct CServerInformationCommand {
    char padding00[0x18];
    ServerInfoPayload payload; // +0x18, GUESS: embedded server information subobject
};

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: begins writing a command entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token or delimiter

extern "C" EU5_ABI unsigned long long ServerInformationCommand_Serialize(CServerInformationCommand* self, void* context); // GUESS: serializes the server information command
