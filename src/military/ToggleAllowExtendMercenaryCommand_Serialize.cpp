#include "ToggleAllowExtendMercenaryCommand_Serialize.h"

// Writes the command's state field to the archive if it is not -1.
// Writes the command's flag field to the archive if it is 0.
extern "C" void EU5_ABI ToggleAllowExtendMercenaryCommand_Serialize(CToggleAllowExtendMercenaryCommand* self, void* archive)
{
    constexpr unsigned int kUnknownToken30E1 = 0x30E1u; // GUESS: serializer token
    constexpr unsigned int kUnknownFlagTag = 0x27FEu; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->mercenaryState != -1)
    {
        Serializer_BeginField(archive);
        Serializer_WriteToken(archive, kUnknownToken30E1);
        Serializer_WriteToken(archive, kAssignToken);
        Serializer_WriteUInt32(archive, static_cast<unsigned int>(self->mercenaryState));
        Serializer_WriteToken(archive, kEndEntryToken);
    }

    if (self->allowExtend == 0)
    {
        Serializer_BeginField(archive);
        Serializer_WriteToken(archive, kUnknownFlagTag);
        Serializer_WriteToken(archive, kAssignToken);
        Serializer_WriteFlag(archive, static_cast<unsigned int>(self->allowExtend));
        return Serializer_WriteToken(archive, kEndEntryToken);
    }
}
