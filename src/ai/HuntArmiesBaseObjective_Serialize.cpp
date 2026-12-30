#include "HuntArmiesBaseObjective_Serialize.h"

// Saves the enemy identifier unless it is -1, and the locations when there are any.
extern "C" EU5_ABI void HuntArmiesBaseObjective_Serialize(CHuntArmiesBaseObjective* self, void* writer)
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kEnemyToken = 0x2DD2; // "enemy" in the game's token table
    constexpr int kLocationsToken = 0x2DC0; // "locations" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->enemyId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kEnemyToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->enemyId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->locationCount != 0) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kLocationsToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteLocations(writer, static_cast<void*>(self->locations));
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
