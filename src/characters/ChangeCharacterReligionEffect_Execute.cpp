#include "ChangeCharacterReligionEffect_Execute.h"

// Resolves the character from the current scope and evaluates the target religion scope expression.
// If the resolved religion is valid, changes the character's religion.
// Otherwise formats and reports an error message for the invalid target.
extern "C" EU5_ABI void ChangeCharacterReligionEffect_Execute(
    CChangeCharacterReligionEffect* self,
    ScopeContext* scopeContext) { // GUESS: executes change-character-religion script effect
    constexpr u16 kScopeTypeCharacter = 0x000Bu;
    constexpr u16 kScopeTypeReligion = 0x0013u;
    constexpr u32 kInvalidId = 0xFFFFFFFFu;
    constexpr u32 kBufferCapacity = 0x200u;
    constexpr i32 kMaxWrittenLength = 0x1FF;

    const ScopeValue* currentScope = scopeContext->currentScope;
    u32 characterId = kInvalidId;
    if (currentScope->scopeType == kScopeTypeCharacter) {
        characterId = currentScope->objectId;
    }
    Character* character = Character_ResolveById(&characterId);

    ScopeValue targetScope;
    ScopeExpression_Evaluate(
        &self->religionTarget,
        &targetScope,
        scopeContext,
        &self->sourceLocation,
        0u,
        0u);

    u32 religionId = kInvalidId;
    if (targetScope.scopeType == kScopeTypeReligion) {
        religionId = targetScope.objectId;
    }
    Religion* targetReligion = Religion_ResolveById(&religionId);

    if (targetReligion->vtable->isValid(targetReligion)) {
        ChangeCharacterReligion(character, targetReligion, true);
    } else {
        FixedMessageBuffer msgBuf;
        msgBuf.length = 0;
        i32 written = FormatString(
            msgBuf.text,
            kBufferCapacity,
            kInvalidScopeFormat,
            kTargetLabel_ChangeCharacterReligionEffect);
        msgBuf.length = (written < kMaxWrittenLength) ? written : kMaxWrittenLength;

        ErrorStringView errorView;
        errorView.text = msgBuf.text;
        errorView.length = static_cast<u32>(MeasureString(msgBuf.text));
        errorView.ownsBuffer = 0u;

        ReportEffectError(self, &errorView);
    }
}
