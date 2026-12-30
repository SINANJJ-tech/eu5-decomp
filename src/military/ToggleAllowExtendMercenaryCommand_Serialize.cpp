#include "ToggleAllowExtendMercenaryCommand_Serialize.h"

// Saves the mercenary identifier unless it is -1, and the allow flag when it is 0.
extern "C" void EU5_ABI ToggleAllowExtendMercenaryCommand_Serialize(CToggleAllowExtendMercenaryCommand* self, void* archive)
{
    constexpr unsigned int kMercenaryToken = 0x30E1u; // "mercenary" in the game's token table
    constexpr unsigned int kAllowToken = 0x27FEu; // "allow" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->mercenaryId != -1)
    {
        Serializer_BeginField(archive);
        Serializer_WriteToken(archive, kMercenaryToken);
        Serializer_WriteToken(archive, kAssignToken);
        Serializer_WriteUInt32(archive, static_cast<unsigned int>(self->mercenaryId));
        Serializer_WriteToken(archive, kEndEntryToken);
    }

    if (self->allow == 0)
    {
        Serializer_BeginField(archive);
        Serializer_WriteToken(archive, kAllowToken);
        Serializer_WriteToken(archive, kAssignToken);
        Serializer_WriteFlag(archive, static_cast<unsigned int>(self->allow));
        return Serializer_WriteToken(archive, kEndEntryToken);
    }
}
