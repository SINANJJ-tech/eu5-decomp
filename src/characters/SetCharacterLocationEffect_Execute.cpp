#include "SetCharacterLocationEffect_Execute.h"

namespace {

void reportMissing(SetCharacterLocationEffect* effect, Scratch& scratch, const char* subject) {
    scratch.message.length = 0;
    Message& message = scratch.message;
    int size = FormatString(message.text, 512, kInvalidScopeFormat, subject);
    message.length = size < 511 ? size : 511;
    StringView view{message.text, MeasureString(message.text), 0};
    ReportEffectError(effect, &view);
}

} // namespace

// Resolves the current scope's character and evaluates the effect's location selector.
// Reports a diagnostic error if either the character or selected location is invalid;
// otherwise writes the location identifier, clamped to 0xffff, into the character.
extern "C" EU5_ABI void SetCharacterLocationEffect_Execute(SetCharacterLocationEffect* self, Context* context) { // GUESS: executes the set character location effect
    constexpr unsigned short kCharacterScopeKind = 11;
    const Scope& scope = *context->current;
    Scratch scratch;
    scratch.id = scope.kind == kCharacterScopeKind ? scope.id : ~Id{0};
    Character* character = Character_ResolveById(&scratch.id);
    Location* target = SelectLocation(self->selector, context, self->source);
    if (!character->vtable->isValid(character)) {
        return reportMissing(self, scratch, kScopeLabel);
    }
    if (!target->vtable->isValid(target)) {
        return reportMissing(self, scratch, kTargetLabel);
    }

    constexpr Id kNoLocation = 0xffff;
    character->location = static_cast<unsigned short>(target->id < kNoLocation ? target->id : kNoLocation);
}
