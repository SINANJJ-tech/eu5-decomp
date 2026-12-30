#include "DynastyHomeLink_Resolve.h"

// Clears the output scope, then resolves and validates the dynasty from the current scope.
// If the dynasty is valid, looks up its home location in the location registry (falling back to the default location) and writes the location scope to out.
extern "C" EU5_ABI Scope* DynastyHomeLink_Resolve(DynastyHomeLink*, Scope* out, ScopeContext* context) { // GUESS: resolves the home location scope for the current dynasty scope
    constexpr unsigned short kDynastyScopeKind = 12;
    constexpr unsigned short kLocationScopeKind = 7;
    constexpr unsigned int kInvalidId = ~0u;

    volatile Scope* result = out;
    result->header = 0;
    result->value = 0;

    Scope* current = context->current;
    unsigned int id = current->kind == kDynastyScopeKind ? static_cast<unsigned int>(current->value) : kInvalidId;
    Dynasty* dynasty = Dynasty_ResolveById(&id);
    if (!dynasty->vtable->isValid(dynasty)) {
        return out;
    }

    LocationRegistry* registry = gLocationRegistry;
    Location** slot = &gDefaultLocation;
    if (registry) {
        int index = dynasty->homeIndex;
        if (index && index < registry->count) {
            slot = registry->entries + index;
        }
    }

    Location* home = *slot;
    result->kind = kLocationScopeKind;
    result->value = home->id;
    return out;
}
