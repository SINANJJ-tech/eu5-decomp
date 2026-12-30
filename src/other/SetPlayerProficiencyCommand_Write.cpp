#include "SetPlayerProficiencyCommand_Write.h"

constexpr unsigned int kInvalidId = 0xFFFFFFFFu; // GUESS: marks an unset identifier
constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
constexpr unsigned int kPlayerProficiencyToken = 0x392Cu; // "player_proficiency" in the game's token table
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kMaxProficiencyTableIndex = 5u;

// Saves the country identifier if it is set, and the name of the player proficiency.
// The name comes from a table, or from a default when the index is out of range.
// Writes one or two closing tokens depending on the context flag and returns the last result.
extern "C" unsigned long long EU5_ABI SetPlayerProficiencyCommand_Write(void* command, void* context) // GUESS: saves the object
{
    auto* cmd = static_cast<CSetPlayerProficiencyCommand*>(command);
    auto* ctx = static_cast<ProficiencyContext*>(context);

    if (cmd->countryId != kInvalidId) {
        Serializer_BeginField(ctx);
        Serializer_WriteToken(ctx, kCountryToken);
        Serializer_WriteToken(ctx, kAssignToken);
        Serializer_WriteUInt32(ctx, cmd->countryId);
        Serializer_WriteToken(ctx, kEndEntryToken);
    }

    Serializer_BeginField(ctx);
    Serializer_WriteToken(ctx, kPlayerProficiencyToken);
    Serializer_WriteToken(ctx, kAssignToken);

    unsigned int index = cmd->proficiencyIndex;
    void* selected = (index <= kMaxProficiencyTableIndex)
        ? gProficiencyTable[index].selectedCommand
        : static_cast<void*>(gDefaultLevyCommand);

    ProficiencyResult local;
    local.selectedCommand = selected;
    local.resultCode = MeasureString(selected);
    local.successFlag = 0;

    Writer_WriteString(ctx, &local, 1u);

    if (ctx->flag == 0) {
        Serializer_WriteToken(ctx, kEndEntryToken);
    }

    return Serializer_WriteToken(ctx, kEndEntryToken);
}
