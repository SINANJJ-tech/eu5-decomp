#include "SetGameSpeedCommand_Serialize.h"

// Serializes the set game speed command into the output context.
// Returns immediately when the speed is zero; otherwise writes the entry header, tokens, speed value, and terminator.
extern "C" EU5_ABI void SetGameSpeedCommand_Serialize(CSetGameSpeedCommand* self, void* context) // GUESS: serializes the set game speed command
{
    constexpr unsigned int kSpeedToken = 0x6E; // "speed" in the game's token table
    constexpr unsigned int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->speed == 0) {
        return;
    }

    Serializer_BeginField(context, context);
    Serializer_WriteToken(context, kSpeedToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteCount(context, self->speed);
    return Serializer_WriteToken(context, kEndEntryToken);
}
