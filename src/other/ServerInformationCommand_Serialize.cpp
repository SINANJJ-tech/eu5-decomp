#include "ServerInformationCommand_Serialize.h"

// Serializes the server information command into the output context.
// Writes the entry header and opening tokens, delegates to the embedded payload's virtual method, and finishes with the terminator token.
extern "C" EU5_ABI unsigned long long ServerInformationCommand_Serialize(CServerInformationCommand* self, void* context) // GUESS: serializes the server information command
{
    constexpr unsigned int kUnknownTokenF0 = 0xF0; // GUESS: server information field token
    constexpr unsigned int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10; // GUESS: ends an entry

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTokenF0);
    Serializer_WriteToken(context, kAssignToken);
    self->payload.vtable->serialize(&self->payload, context);
    return Serializer_WriteToken(context, kEndEntryToken);
}
