#include "WinWarObjective_Serialize.h"

// Checks whether the objective's integer field at offset 0x30 is set (not -1).
// When set, writes a record header, field token, assignment token, the integer field value, and a closing token to the writer.
extern "C" EU5_ABI void WinWarObjective_Serialize(CWinWarObjective* self, void* writer) { // GUESS: serializes win-war objective field
    constexpr int kUnsetValue = -1;
    constexpr int kUnknownFieldToken = 0x2B3F; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->unknown_30 == kUnsetValue) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownFieldToken);
    Serializer_WriteToken(writer, kAssignToken);
    int value = self->unknown_30;
    Serializer_WriteUInt32(writer, value);
    Serializer_WriteToken(writer, kEndEntryToken);
}
