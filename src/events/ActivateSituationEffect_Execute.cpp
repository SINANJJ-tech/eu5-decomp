#include "ActivateSituationEffect_Execute.h"

// Evaluates the effect's target expression to obtain a situation definition and checks its first
// virtual method. When valid, looks up the situation instance pointer in the global situation table
// by index (falling back to a default slot if out of range) and activates it when non-null.
extern "C" EU5_ABI void ActivateSituationEffect_Execute(
    CActivateSituationEffect* self,
    void* context)
{
    ScopeEvalBuffer buffer;
    ScopeExpression_Evaluate(self->unknown_50, &buffer, context, self->unknown_10, 0, 0);

    SituationDefinition* definition = ResolveSituationDefinition(&buffer);

    if (definition->vtable->isValid(definition)) {
        GameState* gameState = gGameState;
        SituationTable* table = gameState->situationTable;
        int index = definition->situationIndex;
        unsigned long long offset = static_cast<unsigned long long>(static_cast<unsigned int>(index)) * 8ULL;
        offset += table->entriesAddress;
        int limit = table->entryCount;
        void** entry;
        if (index < 0 || index >= limit) {
            entry = &gFallbackSituationEntry;
        } else {
            entry = reinterpret_cast<void**>(offset);
        }
        void* instance = *entry;
        if (instance) {
            ActivateSituationInstance(instance, 1, 0);
        }
    }
}
