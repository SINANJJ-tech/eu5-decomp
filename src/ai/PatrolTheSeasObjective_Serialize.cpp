#include "PatrolTheSeasObjective_Serialize.h"

// Saves the locations when there are any.
extern "C" EU5_ABI void PatrolTheSeasObjective_Serialize(CPatrolTheSeasObjective* self, void* context) // GUESS: saves the object
{
    constexpr unsigned int kLocationsToken = 0x2DC0; // "locations" in the game's token table
    constexpr unsigned int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->locationCount == 0) {
        return;
    }

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kLocationsToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteLocations(context, &self->locations);
    return Serializer_WriteToken(context, kEndEntryToken);
}
