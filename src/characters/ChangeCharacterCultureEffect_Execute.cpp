#include "ChangeCharacterCultureEffect_Execute.h"

namespace {

void reportMissingCulture(ChangeCharacterCultureEffect* effect, Scratch& scratch) {
    scratch.diagnostic.length = 0;
    Message& message = scratch.diagnostic;
    int size = FormatString(message.text, 512, kInvalidScopeFormat, kCultureKey);
    message.length = size < 511 ? size : 511;
    StringView view{message.text, MeasureString(message.text), 0};
    ReportEffectError(effect, &view);
}

} // namespace

// Resolves the current scope's character and evaluates the effect's culture selector to resolve a culture.
// Reports a diagnostic error if the resolved culture is invalid, then assigns the culture's identifier
// to the character and returns that identifier.
extern "C" EU5_ABI Id ChangeCharacterCultureEffect_Execute(ChangeCharacterCultureEffect* self, Context* context) { // GUESS: executes the change character culture effect
    constexpr unsigned short kCharacterScopeKind = 11;
    constexpr unsigned short kCultureScopeKind = 18;
    Scratch scratch;
    scratch.subject = context->current->idFor(kCharacterScopeKind);
    Character* subject = Character_ResolveById(&scratch.subject);

    scratch.selection = Scope{};
    ScopeExpression_Evaluate(&self->culture, &scratch.selection, context, self->metadata, 0, 0);
    Id selected = scratch.selection.idFor(kCultureScopeKind);
    Culture* culture = ResolveCulture(&selected);
    if (!culture->vtable->isValid(culture)) {
        reportMissingCulture(self, scratch);
    }

    return subject->cultureId = culture->id;
}
