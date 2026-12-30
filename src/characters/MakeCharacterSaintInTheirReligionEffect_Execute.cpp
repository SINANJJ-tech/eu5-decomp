#include "MakeCharacterSaintInTheirReligionEffect_Execute.h"

// Resolves the subject character from the current scope and the target country either from the effect's
// country selector or from the current scope. Looks up the character's own religion and invokes saint
// creation with fixed options.
extern "C" EU5_ABI void MakeCharacterSaintInTheirReligionEffect_Execute(MakeCharacterSaintInTheirReligionEffect* effect, Context* context) {
    constexpr unsigned short kCharacterScope = 11;
    constexpr unsigned short kCountryScope = 8;
    // GUESS: this is 5001 * 8760, so it may be an empty date (year 1) counted in hours.
    constexpr unsigned kUnknownSaintOptionCode = 0x029c77f8u;

    // Callbacks observe the same local address in successive roles.
    union {
        Id id;
        Scope selected;
        SaintOptions options;
    } scratch;

    scratch.id = context->current->idFor(kCharacterScope);
    Character* subject = Character_ResolveById(&scratch.id);

    Country* country;
    if (effect->selector.present) {
        scratch.selected = Scope{};
        ScopeExpression_Evaluate(
            &effect->selector, &scratch.selected, context, effect->metadata, 0, 0);
        Id selectedId = scratch.selected.idFor(kCountryScope);
        country = Country_ResolveById2(&selectedId);
    } else {
        scratch.id = context->current->idFor(kCountryScope);
        country = Country_ResolveById2(&scratch.id);
    }

    Religion* religion = Religion_ResolveById(&subject->religionRef);
    scratch.options = SaintOptions{kUnknownSaintOptionCode, ~Id{0}};
    MakeCharacterSaint(religion, subject, country, 0, &scratch.options);
}
