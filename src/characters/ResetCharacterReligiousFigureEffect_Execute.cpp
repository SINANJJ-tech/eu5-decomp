#include "ResetCharacterReligiousFigureEffect_Execute.h"

// Resolves the character from the current scope and, if valid, sets its religious figure to the default value.
// When the resolved character is invalid, it formats a null-scope error message into a stack buffer and reports it.
extern "C" EU5_ABI void ResetCharacterReligiousFigureEffect_Execute(
    CResetCharacterReligiousFigureEffect* effect,
    const EffectContext* context) {
    const ScopeValue* scope = context->scope;
    u32 characterId = kInvalidCharacterId;
    if (scope->typeTag == kCharacterScopeTag) {
        characterId = scope->objectId;
    }

    Character* character = Character_ResolveById(&characterId);
    if (character->vtable->isValid(character)) {
        void* religiousFigure = kDefaultReligiousFigure;
        SetCharacterReligiousFigure(character, religiousFigure);
        return;
    }

    FixedString512 message;
    message.length = 0;

    const i32 written = FormatString(message.data, kErrorBufferCapacity, kInvalidScopeFormat, kScopeLabel);
    message.length = (written < kErrorMaxLength) ? written : kErrorMaxLength;

    ErrorStringView errorView;
    errorView.data = message.data;
    errorView.length = MeasureString(message.data);
    errorView.isOwned = 0;

    ReportEffectError(effect, &errorView);
}
