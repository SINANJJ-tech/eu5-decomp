#include "CreateNewReligionCommand_Serialize.h"

// Saves the country identifier and the name of the new religion.
// The name comes from inline or heap storage, depending on the high bit of its flags byte.
// Returns the result of the last token write.
extern "C" unsigned long long EU5_ABI CreateNewReligionCommand_Serialize(CCreateNewReligionCommand* self, CommandWriter* writer) // GUESS: saves the object
{
    constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
    constexpr unsigned int kNameToken = 0x1Bu; // "name" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
    constexpr unsigned int kHeapStringMask = 0x80u;
    constexpr unsigned int kInlineLengthMask = 0x0Fu;

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kCountryToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, self->countryId);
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
    Serializer_WriteToken(writer, kNameToken);
    Serializer_WriteToken(writer, kAssignToken);
    Writer_WriteString(writer, &slice, 0ULL);
    return Serializer_WriteToken(writer, kEndEntryToken);
}
