#include "RulerLink_Resolve.h"

// Looks up the country identified by the current scope and checks its validity.
// If valid, reads the ruler character ID from the country's government (or the fallback government if a second validity check fails) and writes a character scope to out; otherwise writes an empty scope.
extern "C" EU5_ABI Scope* RulerLink_Resolve(RulerLink*, Scope* out, ScopeContext* context) { // GUESS: resolves the ruler character scope for the current country scope
    constexpr unsigned short kCountryScopeKind = 8;
    constexpr unsigned short kCharacterScopeKind = 11;
    constexpr unsigned int kInvalidId = ~0u;

    Scope* current = context->current;
    unsigned int id = current->kind == kCountryScopeKind ? static_cast<unsigned int>(current->value) : kInvalidId;
    Country* country = Country_ResolveById(&id);

    unsigned short kind = 0;
    unsigned int rulerId = 0;
    if (country->validity.check()) {
        Government* government = country->validity.check()
            ? &country->government
            : gFallbackGovernment;
        rulerId = government->rulerId;
        kind = kCharacterScopeKind;
    }

    volatile Scope* result = out;
    result->kind = kind;
    result->flags = 0;
    result->value = rulerId;
    return out;
}
