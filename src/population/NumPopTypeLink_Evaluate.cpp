#include "NumPopTypeLink_Evaluate.h"

// Resolves the current scope as a location from the registry (falling back to the default location
// when missing or invalid) and validates the pop type argument. Writes the looked-up population
// value, or zero if the pop type is invalid, as a number scope into out and returns out.
extern "C" EU5_ABI Scope* NumPopTypeLink_Evaluate(NumPopTypeLink*, Scope* out, Context* context) {
    constexpr unsigned short kLocationScope = 7;
    constexpr unsigned short kNumberScope = 2;

    Location* location = nullptr;
    Scope* current = context->current;
    if (current->kind == kLocationScope && gLocationRegistryReady) {
        LocationRegistry* registry = gGameState;
        int index = static_cast<int>(current->value);
        // Out-of-range IDs still send the default through validation.
        location = index > 0 && index < registry->count
            ? registry->entries[index]
            : gDefaultLocation;
        if (location && !location->vtable->isValid(location)) location = nullptr;
    }
    if (!location) location = gDefaultLocation;

    PopType* type = context->argument->type;
    volatile Scope* result = out;
    result->flags = 0;

    // Snapshot both sources before the type check can change them.
    Population* population = location->population;
    Population* shared = gSharedPopulation;
    Value value = 0;
    if (type->vtable->isValid(type)) {
        value = *LookupPopTypeCount(population ? population : shared, type);
    }
    result->kind = kNumberScope;
    result->value = value;
    return out;
}
