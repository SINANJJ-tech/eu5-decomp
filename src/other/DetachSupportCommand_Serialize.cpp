#include "DetachSupportCommand_Serialize.h"

// Saves the unit identifier unless it is 0xFFFFFFFF.
extern "C" EU5_ABI void DetachSupportCommand_Serialize(CDetachSupportCommand* self, PacketWriter* writer) { // GUESS: saves the object
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu; // GUESS: marks an unset identifier
    constexpr unsigned int kUnitToken = 0x27F7u; // "unit" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->unitId == kInvalidId) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnitToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->unitId);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
