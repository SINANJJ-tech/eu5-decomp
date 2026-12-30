#include "ConstructBuildingCommand_Execute.h"

// Looks up a location pointer using the command's 16-bit location index, falling back to the global fallback slot when the table is null or the index is invalid.
// Resolves the country from the embedded sub-object and forwards both values along with command data to the construction handler.
extern "C" unsigned long long EU5_ABI ConstructBuildingCommand_Execute(CConstructBuildingCommand* self, void* userData) // GUESS: resolves the location and the country, then executes construction
{
    void* auxiliaryPointer = self->auxiliaryPointer;
    void* const globalTablePointer = gGameState;
    void* const fallbackSlotAddress = &gDefaultLocation;
    void* selectedSlot;
    if (globalTablePointer == nullptr) {
        selectedSlot = fallbackSlotAddress;
    } else {
        LocationTable* table = static_cast<LocationTable*>(globalTablePointer);
        unsigned short locationIndex = self->subObject.locationIndex;
        unsigned int entryOffset = static_cast<unsigned int>(locationIndex) * 8u;
        unsigned long long selectedAddress = table->baseAddress + static_cast<unsigned long long>(entryOffset);
        if (table->entryCount <= static_cast<int>(locationIndex) || locationIndex == 0) {
            selectedSlot = fallbackSlotAddress;
        } else {
            selectedSlot = reinterpret_cast<void*>(selectedAddress);
        }
    }
    void* location = *reinterpret_cast<void**>(selectedSlot);
    void* fallbackArgument = (globalTablePointer != nullptr) ? fallbackSlotAddress : nullptr;
    void* country = Country_ResolveById(&self->subObject, fallbackArgument);
    return ExecuteBuildingConstruction(country, location, auxiliaryPointer, 0ULL, userData, 0ULL, static_cast<unsigned char>(0), 1);
}
