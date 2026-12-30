#include "ResetCharacterLocationEffect_Execute.h"

// Resolves a character from the context's current scope and checks whether it
// is valid. If valid, clears the character's location ID; otherwise formats a
// null-scope error message and reports it for this effect.
extern "C" EU5_ABI void ResetCharacterLocationEffect_Execute(
    CResetCharacterLocationEffect* self,
    EffectContext* context
) {
    constexpr unsigned short kCharacterScopeType = 0x000Bu;
    constexpr unsigned int kInvalidCharacterId = 0xFFFFFFFFu;
    constexpr unsigned short kInvalidLocationId = 0xFFFFu;
    constexpr int kMaxFormattedLength = 511;

    const ScopeObject* scope = context->scope;
    unsigned int characterId = kInvalidCharacterId;
    if (scope->type == kCharacterScopeType) {
        characterId = scope->objectId;
    }

    Character* character = Character_ResolveById(&characterId);

    if (character->vtable->isValid(character)) {
        character->locationId = kInvalidLocationId;
        return;
    }

    FixedString512 message;
    message.length = 0;

    const int formattedLength = FormatString(
        message.data,
        sizeof(message.data),
        kInvalidScopeFormat,
        kScopeLabel
    );
    message.length =
        (formattedLength < kMaxFormattedLength) ? formattedLength : kMaxFormattedLength;

    StringView view;
    view.data = message.data;
    view.length = MeasureString(message.data);
    view.flags = 0u;

    ReportEffectError(self, &view);
}
