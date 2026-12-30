#include "TransferProvinceOccupationCommand_Serialize.h"

constexpr int kInvalidId = -1;
constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry
constexpr int kFromToken = 0x528; // "from" in the game's token table
constexpr int kToToken = 0x529; // "to" in the game's token table
constexpr int kProvinceToken = 0x27D2; // "province" in the game's token table

// Serializes the command's province identifier, source country identifier, and
// target country identifier into the context in that order whenever each field
// is not -1.
extern "C" EU5_ABI void TransferProvinceOccupationCommand_Serialize(CTransferProvinceOccupationCommand* command, SerializerContext* context) // GUESS: serializes the transfer province occupation command
{
    if (command->provinceId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kProvinceToken);
        Serializer_WriteToken(context, kAssignToken);
        int provinceId = command->provinceId;
        Serializer_WriteUInt32(context, provinceId);
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (command->sourceCountryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kFromToken);
        Serializer_WriteToken(context, kAssignToken);
        int sourceCountryId = command->sourceCountryId;
        Serializer_WriteUInt32(context, sourceCountryId);
        Serializer_WriteToken(context, kEndEntryToken);
    }

    if (command->targetCountryId != kInvalidId) {
        Serializer_BeginField(context);
        Serializer_WriteToken(context, kToToken);
        Serializer_WriteToken(context, kAssignToken);
        int targetCountryId = command->targetCountryId;
        Serializer_WriteUInt32(context, targetCountryId);
        return Serializer_WriteToken(context, kEndEntryToken);
    }
}
