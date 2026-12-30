#include "CreateNewReligionCommand_Serialize.h"

// Serializes the command's identifier and religion name string to the target writer.
// The name is resolved either inline or from heap storage depending on the high bit of its flags byte.
// Returns the result of the final end-of-field token write.
extern "C" unsigned long long EU5_ABI CreateNewReligionCommand_Serialize(CCreateNewReligionCommand* self, CommandWriter* writer) // GUESS: serializes create new religion command fields
{
    constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken1B = 0x1Bu; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
    constexpr unsigned int kHeapStringMask = 0x80u;
    constexpr unsigned int kInlineLengthMask = 0x0Fu;

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken2CD7);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->religionId);
    Serializer_WriteToken(writer, kEndEntryToken);

    unsigned char flags = self->name.flags;
    void* data;
    unsigned int length;
    if ((flags & kHeapStringMask) == 0u) {
        data = &self->name;
        length = flags & kInlineLengthMask;
    } else {
        length = self->name.heapLength;
        data = self->name.heapData;
    }

    StringSlice slice;
    slice.data = data;
    slice.length = length;
    slice.flag = 0;

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken1B);
    Serializer_WriteToken(writer, kAssignToken);
    Writer_WriteString(writer, &slice, 0ULL);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
