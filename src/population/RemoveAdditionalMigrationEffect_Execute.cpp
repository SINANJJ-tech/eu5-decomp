#include "RemoveAdditionalMigrationEffect_Execute.h"

// Resolves the source entity from the current scope, evaluates two embedded expressions to obtain
// the migration target handle and secondary entity, and invokes the migration removal helper.
// Returns the 64-bit result from the migration removal call.
extern "C" EU5_ABI unsigned long long RemoveAdditionalMigrationEffect_Execute(
    CRemoveAdditionalMigrationEffect* self,
    ScriptScopeObject** scopeSlot)
{
    ScriptScopeObject* scope = *scopeSlot;
    ScopeVariant variant;
    variant.initial = (scope->tag == kUnknownScopeTagSource) ? scope->value : kInvalidEntityId;

    void* sourceEntity = ResolveTargetScope(&variant);

    ScopeExpression_Evaluate(&self->unknown_50, &variant, scopeSlot, &self->unknown_10, 0u, 0u);

    unsigned int localId = (variant.tag == kUnknownScopeTagTarget) ? variant.value : kInvalidEntityId;

    MigrationTargetHandle* targetHandle = ResolveSecondScope(&localId);

    ScopeExpression_Evaluate(&self->unknown_D8, &variant, scopeSlot, &self->unknown_10, 0u, 0u);

    localId = (variant.tag == kUnknownScopeTagSecondary) ? variant.value : kInvalidEntityId;

    void* secondaryEntity = CabinetAction_ResolveById(&localId);

    return RemoveAdditionalMigration(sourceEntity, targetHandle->value, secondaryEntity);
}
