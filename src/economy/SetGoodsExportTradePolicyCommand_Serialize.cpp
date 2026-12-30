#include "SetGoodsExportTradePolicyCommand_Serialize.h"

constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kModifierToken = 0xC1Fu; // "modifier" in the game's token table
constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
constexpr unsigned int kGoodsToken = 0x314Eu; // "goods" in the game's token table

// Saves the country identifier, the goods through a virtual call, and the
// embedded policy modifier at offset 0x30. Returns the result of the last token write.
extern "C" EU5_ABI unsigned long long SetGoodsExportTradePolicyCommand_Serialize(CSetGoodsExportTradePolicyCommand* command, void* context) // GUESS: saves the object
{
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kCountryToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, command->countryId);
    Serializer_WriteToken(context, kEndEntryToken);

    PolicyTargetWrapper* wrapper = command->goods;
    VirtualBaseTable* vbTable = wrapper->vbTable;
    int offset = vbTable->baseOffset;
    SerializableSubobject* subobject =
        reinterpret_cast<SerializableSubobject*>(reinterpret_cast<char*>(wrapper) + offset + 8);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kGoodsToken);
    Serializer_WriteToken(context, kAssignToken);

    SerializableSubobjectVTable* vtable = subobject->vtable;
    vtable->serialize(subobject, context);

    Serializer_WriteToken(context, kEndEntryToken);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kModifierToken);
    Serializer_WriteToken(context, kAssignToken);

    Stream_WriteSubObject(context, command->modifier);

    return Serializer_WriteToken(context, kEndEntryToken);
}
