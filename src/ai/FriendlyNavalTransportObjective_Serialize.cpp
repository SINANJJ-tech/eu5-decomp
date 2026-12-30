#include "FriendlyNavalTransportObjective_Serialize.h"

constexpr unsigned int kShipDisembarkLocationToken = 0x354Fu; // "ship_disembark_location" in the game's token table
constexpr unsigned int kShipEmbarkLocationToken = 0x354Eu; // "ship_embark_location" in the game's token table
constexpr unsigned int kEstimatedTransportCostToken = 0x3E34u; // "estimated_transport_cost" in the game's token table
constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

// Saves the unloading location, the loading location and the estimated transport cost.
// The cost is stored directly after the objective record. Returns the result of the last token write.
extern "C" EU5_ABI unsigned long long FriendlyNavalTransportObjective_Serialize(CFriendlyNavalTransportObjective* objective, TransportContext* context) {
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kShipDisembarkLocationToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, objective->disembarkLocationId);
    Serializer_WriteToken(context, kEndEntryToken);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kShipEmbarkLocationToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, objective->embarkLocationId);
    Serializer_WriteToken(context, kEndEntryToken);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kEstimatedTransportCostToken);
    Serializer_WriteToken(context, kAssignToken);
    Stream_WriteSubObject(context, objective + 1);

    return Serializer_WriteToken(context, kEndEntryToken);
}
