#include "AddSpreaderEffect_Execute.h"

// Looks up the primary effect target from the tagged definition header, creates a spreader instance, and evaluates a secondary target into a stack query slot.
// Resolves the character and applies the spreader to the primary target, returning the finalization result.
extern "C" EU5_ABI unsigned long long AddSpreaderEffect_Execute(CAddSpreaderEffect* effect, EffectApplyParams* params) // GUESS: executes add-spreader effect
{
    AddSpreaderFrame stack;

    unsigned int chosen = kInvalidSpreaderId;
    unsigned int id = kInvalidSpreaderId;
    if (params->def->tag == kSpreaderDefTag) {
        id = params->def->id;
    }
    stack.query.head.raw = id;

    EffectTarget* effectTarget = LookupSpreaderEffectTarget(&stack.query);
    Spreader* spreader = CreateSpreader(&effect->unknown_C8, params, &effect->unknown_10);

    ScopeExpression_Evaluate(&effect->unknown_50, &stack.query, params, &effect->unknown_10, 0u, 0u);

    if (stack.query.head.tag == kSpreaderResultTag) {
        chosen = stack.query.value;
    }
    stack.resolvedId = chosen;

    Character* character = Character_ResolveById2(&stack.resolvedId);
    unsigned int characterId = character->characterId;

    return ApplySpreaderToTarget(effectTarget, characterId, spreader);
}
