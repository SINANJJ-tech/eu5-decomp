#include "RebelIsSupportedByCharacter_Evaluate.h"

// Resolves the rebel in the current scope and evaluates the trigger's target expression to resolve a character.
// Returns false if the rebel's eligibility field is zero; otherwise returns whether the character's supported rebel (using the fallback data block when null) resolves to the same rebel.
extern "C" EU5_ABI bool RebelIsSupportedByCharacter_Evaluate(RebelIsSupportedByCharacter* trigger, TriggerContext* context) { // GUESS: checks whether the target character supports the current rebel
    constexpr unsigned short kRebelScopeKind = 30;
    constexpr unsigned short kCharacterScopeKind = 11;

    unsigned int currentId = context->current->as(kRebelScopeKind);
    Rebel* rebel = Rebel_ResolveById(&currentId);

    Scope targetScope;
    void* environment = trigger->vtable->getEnvironment(trigger);
    ScopeExpression_Evaluate(&trigger->target, &targetScope, context, environment, 0, 0);
    unsigned int characterId = targetScope.as(kCharacterScopeKind);
    Character* character = Character_ResolveById2(&characterId);

    if (!rebel->eligibility) {
        return false;
    }

    CharacterData* data = character->data;
    if (!data) {
        data = gFallbackCharacterStats;
    }
    return Rebel_ResolveById(&data->supportedRebelId) == rebel;
}
