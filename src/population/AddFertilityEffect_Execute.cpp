#include "AddFertilityEffect_Execute.h"

// Resolves the character in the current scope and evaluates the effect's fertility delta expression.
// If the character's stats block (or the fallback stats block when null) is valid, adds the delta to fertility and clamps the signed result to [0, 10000000].
extern "C" EU5_ABI void AddFertilityEffect_Execute(AddFertilityEffect* effect, EffectContext* context) { // GUESS: adds an evaluated delta to a character's fertility
    constexpr unsigned short kCharacterScopeKind = 11;
    constexpr unsigned int kInvalidId = ~0u;
    constexpr long long kMaxFertility = 10000000;

    Scope* scope = context->current;
    unsigned int id = scope->kind == kCharacterScopeKind ? scope->id : kInvalidId;
    Character* character = Character_ResolveById(&id);

    unsigned long long delta;
    ValueExpression_Evaluate(
        reinterpret_cast<ValueExpression*>(effect->expression),
        &delta,
        context,
        context->environment,
        reinterpret_cast<EffectMetadata*>(effect->metadata));

    CharacterStats* stats = character->stats;
    if (!stats) {
        stats = gFallbackCharacterStats;
    }
    if (!stats->vtable->isValid(stats)) {
        return;
    }

    long long sum = static_cast<long long>(stats->fertility + delta);
    long long clamped = sum < 0 ? 0 : (sum > kMaxFertility ? kMaxFertility : sum);
    stats->fertility = static_cast<unsigned long long>(clamped);
}
