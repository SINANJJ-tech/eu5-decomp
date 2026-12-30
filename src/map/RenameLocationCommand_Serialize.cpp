#include "RenameLocationCommand_Serialize.h"

// Writes the command's location identifier and name string to the target writer.
// The name is resolved either as an inline buffer or a heap buffer depending on the high bit of nameFlags.
// Returns the result of the final end-of-field token write.
extern "C" unsigned long long EU5_ABI RenameLocationCommand_Serialize(CRenameLocationCommand* self, CommandWriter* writer) // GUESS: serializes rename location command fields
{
    constexpr unsigned int kLocationToken = 0x27F6u; // "location" in the game's token table
    constexpr unsigned int kNameToken = 0x1Bu; // "name" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
    constexpr unsigned char kHeapStringMask = 0x80u;
    constexpr unsigned char kInlineLengthMask = 0x0Fu;

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kLocationToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->locationId);
    Serializer_WriteToken(writer, kEndEntryToken);

    StringSlice nameSlice;
    unsigned char flags = self->nameFlags;
    if ((flags & kHeapStringMask) == 0) {
        nameSlice.data = static_cast<void*>(&self->nameData);
        nameSlice.length = flags & kInlineLengthMask;
    } else {
        nameSlice.data = self->nameData;
        nameSlice.length = self->nameLength;
    }
    nameSlice.flag = 0;

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kNameToken);
    Serializer_WriteToken(writer, kAssignToken);
    Writer_WriteString(writer, &nameSlice, 0);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
