#include "HasSiegeTrigger_Evaluate.h"

// Looks up the location referenced by the current scope in the location manager, falling back to the default location if invalid or out of range.
// Returns 0 if the location's siege handle is invalid; otherwise resolves the siege and returns the result of its active check.
extern "C" EU5_ABI unsigned char HasSiegeTrigger_Evaluate( // GUESS: evaluates whether scoped location has an active siege
    CHasSiegeTrigger* self,
    TriggerContext* context) {
    static_cast<void>(self);

    constexpr u16 kExpectedScopeType = 7;
    constexpr u32 kInvalidSiegeHandle = 0xFFFFFFFFU;

    LocationObject* location = nullptr;
    const ScopeObject* scope = context->scope;

    if (scope->type == kExpectedScopeType && gLocationRegistryReady != 0U) {
        const LocationManager* manager = gGameState;
        const u64 rawId = scope->rawId;
        const i32 index = static_cast<i32>(rawId);

        LocationObject* const* slot =
            (index > 0 && index < manager->count)
                ? &manager->entries[static_cast<u32>(rawId)]
                : &gDefaultLocation;

        LocationObject* entry = *slot;
        if (entry != nullptr && entry->vtable->isValid(entry) != 0U) {
            location = entry;
        }
    }

    if (location == nullptr) {
        location = gDefaultLocation;
    }

    if (location->siegeHandle.id == kInvalidSiegeHandle) {
        return 0U;
    }

    SiegeObject* siege = ResolveSiege(&location->siegeHandle);
    return siege->vtable->isActive(siege);
}
