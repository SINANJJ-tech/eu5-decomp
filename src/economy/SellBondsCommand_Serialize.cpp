#include "SellBondsCommand_Serialize.h"

// Does nothing if the command's amount field is -1.
// Otherwise starts an entry on the sink, writes the field and assignment tokens,
// re-reads and writes the amount, and finishes with the end-of-entry marker.
extern "C" EU5_ABI void SellBondsCommand_Serialize(CSellBondsCommand* self, NetSink* sink) // GUESS: serializes sell-bonds command amount to sink
{
    constexpr int kInvalidAmount = -1;
    constexpr int kUnknownToken2CD7 = 0x2CD7; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->amount == kInvalidAmount) {
        return;
    }

    Serializer_BeginField(sink);
    Serializer_WriteToken(sink, kUnknownToken2CD7);
    Serializer_WriteToken(sink, kAssignToken);
    Serializer_WriteUInt32(sink, self->amount);
    return Serializer_WriteToken(sink, kEndEntryToken);
}
