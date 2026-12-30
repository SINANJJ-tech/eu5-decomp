#include "AddAdditionalMigrationEffect_Execute.h"

// Resolves the current scope into the migration target and evaluates both
// target expressions into their respective scope objects. Then applies the
// additional migration using the target, a 32-bit field from the first
// resolved object, and the second resolved object.
extern "C" EU5_ABI void AddAdditionalMigrationEffect_Execute( // GUESS: executes the additional migration effect
    CAddAdditionalMigrationEffect* self,
    EffectContext* context) {
    constexpr u32 kInvalidId = 0xFFFFFFFFU;
    constexpr u16 kTargetScopeTag = 0x14U;
    constexpr u16 kSecondScopeTag = 0x16U;
    constexpr u16 kThirdScopeTag = 0x38U;

    const ScopeValue* currentScope = context->currentScope;
    const u32 targetId =
        (currentScope->typeTag == kTargetScopeTag) ? currentScope->id : kInvalidId;
    TargetScopeObject* target = ResolveTargetScope(&targetId);

    ScopeValue evaluatedScope;
    ScopeExpression_Evaluate(
        &self->firstTargetExpr,
        &evaluatedScope,
        context,
        &self->metadata,
        0U,
        0U);
    const u32 secondId =
        (evaluatedScope.typeTag == kSecondScopeTag) ? evaluatedScope.id : kInvalidId;
    SecondScopeObject* secondObj = ResolveSecondScope(&secondId);

    ScopeExpression_Evaluate(
        &self->secondTargetExpr,
        &evaluatedScope,
        context,
        &self->metadata,
        0U,
        0U);
    const u32 thirdId =
        (evaluatedScope.typeTag == kThirdScopeTag) ? evaluatedScope.id : kInvalidId;
    ThirdScopeObject* thirdObj = CabinetAction_ResolveById(&thirdId);

    ApplyAdditionalMigration(target, secondObj->unknown_08, thirdObj);
}
