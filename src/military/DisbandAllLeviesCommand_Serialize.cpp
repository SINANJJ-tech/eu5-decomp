#include "DisbandAllLeviesCommand_Serialize.h"

// Saves the country identifier, and the levy type if typeIndex is not 0.
// The type name comes from a global table, or from a default when the index is above 2.
extern "C" unsigned long long EU5_ABI DisbandAllLeviesCommand_Serialize(CDisbandAllLeviesCommand* self, CommandContext* context) // GUESS: saves the object
{
    constexpr unsigned int kCountryToken = 0x2CD7; // "country" in the game's token table
    constexpr unsigned int kEndEntryToken = 0x10; // GUESS: ends an entry
    constexpr unsigned int kTypeToken = 0xE1; // "type" in the game's token table
    constexpr unsigned int kMaxTypeIndex = 2;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kCountryToken);
    Serializer_WriteToken(context, 1);

    unsigned int countryId = self->countryId;
    Serializer_WriteUInt32(context, countryId);

    unsigned long long earlyResult = Serializer_WriteToken(context, kEndEntryToken);
    if (self->typeIndex == 0) {
        return earlyResult;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kTypeToken);
    Serializer_WriteToken(context, 1);

    unsigned int typeIndex = self->typeIndex;
    void* selectedCommand;
    if (typeIndex <= kMaxTypeIndex) {
        selectedCommand = gLevyCommandTable[typeIndex].selectedCommand;
    } else {
        selectedCommand = &gDefaultLevyCommand;
    }

    volatile DisbandParams params;
    params.selectedCommand = selectedCommand;
    params.descriptorLength = MeasureString(selectedCommand);
    params.flag = 0;

    Writer_WriteString(context, &params, 1);

    if (context->skipExtraFinalCall == 0) {
        Serializer_WriteToken(context, kEndEntryToken);
    }

    return Serializer_WriteToken(context, kEndEntryToken);
}
