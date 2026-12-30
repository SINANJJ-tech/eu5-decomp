#include "HeirLink_Evaluate.h"

// Resolves the current scope as a country and, if valid, looks up the heir character id
// from its government (or the shared fallback government if a recheck fails).
// Writes the resulting character scope, or an empty scope if invalid, into out and returns out.
extern "C" EU5_ABI Scope* HeirLink_Evaluate(HeirLink*, Scope* out, Context* context) {
    constexpr unsigned short kCountryScope = 8;
    constexpr unsigned short kCharacterScope = 11;

    Scope* current = context->current;
    Id id = current->kind == kCountryScope ? static_cast<Id>(current->value) : ~Id{0};
    Country* country = Country_ResolveById(&id);

    unsigned short kind = 0;
    Id heirId = 0;
    if (country->validity.check()) {
        // Only a failed recheck selects the shared government.
        Government* government = country->validity.check()
            ? &country->government
            : gFallbackGovernment;
        heirId = Character_ResolveById2(&government->heir)->id;
        kind = kCharacterScope;
    }

    // Preserve store widths and leave padding untouched.
    volatile Scope* result = out;
    result->kind = kind;
    result->flags = 0;
    result->value = heirId;
    return out;
}
