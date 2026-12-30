#include "FriendlyNavalTransportObjective_Serialize.h"

constexpr unsigned int kUnknownTokenFirst = 0x354Fu; // GUESS: first field token
constexpr unsigned int kUnknownTokenSecond = 0x354Eu; // GUESS: second field token
constexpr unsigned int kUnknownTokenTrailing = 0x3E34u; // GUESS: trailing data field token
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

// Writes two 16-bit fields of the transport objective as separate serialized
// entries, followed by a third entry that hands off the address immediately
// following the objective record. Returns the result of the final token write.
extern "C" EU5_ABI unsigned long long FriendlyNavalTransportObjective_Serialize(CFriendlyNavalTransportObjective* objective, TransportContext* context) {
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTokenFirst);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, objective->unknown_0x12);
    Serializer_WriteToken(context, kEndEntryToken);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTokenSecond);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, objective->unknown_0x10);
    Serializer_WriteToken(context, kEndEntryToken);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTokenTrailing);
    Serializer_WriteToken(context, kAssignToken);
    Stream_WriteSubObject(context, objective + 1);

    return Serializer_WriteToken(context, kEndEntryToken);
}
