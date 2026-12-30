#include "DetachSupportCommand_Serialize.h"

// Writes the command's target identifier into the packet writer as a framed record.
// Returns immediately without writing anything if targetId is 0xFFFFFFFF.
extern "C" EU5_ABI void DetachSupportCommand_Serialize(CDetachSupportCommand* self, PacketWriter* writer) { // GUESS: writes command data into the packet writer
    constexpr unsigned int kInvalidTargetId = 0xFFFFFFFFu; // GUESS: sentinel for unset target identifier
    constexpr unsigned int kUnknownToken27F7 = 0x27F7u; // GUESS: record type identifier
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->targetId == kInvalidTargetId) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken27F7);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->targetId);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
