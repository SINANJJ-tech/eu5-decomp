#include "SetGoodsExportTradePolicyCommand_Serialize.h"

constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
constexpr unsigned int kTokenPolicyData = 0xC1Fu; // GUESS: serializer token
constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: serializer token
constexpr unsigned int kTokenTarget = 0x314Eu; // GUESS: serializer token

// Serializes the command's country identifier, its virtual-base target
// subobject via a virtual call, and the embedded policy payload at offset 0x30
// into the given context. Returns the result of the final end-entry token
// write.
extern "C" EU5_ABI unsigned long long SetGoodsExportTradePolicyCommand_Serialize(CSetGoodsExportTradePolicyCommand* command, void* context) // GUESS: serializes the set goods export trade policy command
{
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownToken2CD7);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, command->countryId);
    Serializer_WriteToken(context, kEndEntryToken);

    PolicyTargetWrapper* wrapper = command->target;
    VirtualBaseTable* vbTable = wrapper->vbTable;
    int offset = vbTable->baseOffset;
    SerializableSubobject* subobject =
        reinterpret_cast<SerializableSubobject*>(reinterpret_cast<char*>(wrapper) + offset + 8);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kTokenTarget);
    Serializer_WriteToken(context, kAssignToken);

    SerializableSubobjectVTable* vtable = subobject->vtable;
    vtable->serialize(subobject, context);

    Serializer_WriteToken(context, kEndEntryToken);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kTokenPolicyData);
    Serializer_WriteToken(context, kAssignToken);

    Stream_WriteSubObject(context, command->policyData);

    return Serializer_WriteToken(context, kEndEntryToken);
}
