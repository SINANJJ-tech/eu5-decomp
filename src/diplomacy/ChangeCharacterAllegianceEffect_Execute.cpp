#include "ChangeCharacterAllegianceEffect_Execute.h"

// Resolves a character object from the current scope and evaluates a second target scope to resolve an allegiance object.
// If either resolved object fails its virtual validity check, returns 0.
// Otherwise populates both tagged values with the resolved object IDs, invokes the callback, and returns 1.
extern "C" EU5_ABI unsigned char ChangeCharacterAllegianceEffect_Execute(
    CChangeCharacterAllegianceEffect* self,
    ScopeContext* scopeContext,
    AllegianceCallback* callback) // GUESS: resolves targets and invokes allegiance callback
{
    EffectData first;
    EffectData second;
    unsigned int secondTag = kInvalidScopeId;
    ScopeValue* source = scopeContext->value;
    unsigned int firstTag = kInvalidScopeId;

    if (source->type == kCharacterScopeType) {
        firstTag = source->value;
    }
    first.tag.full = firstTag;

    EffectObject* firstObject = Character_ResolveById(&first);

    ScopeExpression_Evaluate(
        &self->targetScope,
        &first,
        scopeContext,
        &self->sourceScope,
        0,
        0);

    if (first.tag.shortValue == kAllegianceScopeType) {
        secondTag = first.value.lowPart;
    }
    second.tag.full = secondTag;

    EffectObject* secondObject = Rebel_ResolveById(&second);

    if (firstObject->vtable->isValid(firstObject) == 0) {
        return 0;
    }
    if (secondObject->vtable->isValid(secondObject) == 0) {
        return 0;
    }

    first.tag.full = kCharacterScopeType;
    first.value.full = firstObject->id;
    second.tag.full = kAllegianceScopeType;
    second.value.full = secondObject->id;

    callback->vtable->invoke(
        callback,
        &first,
        &second,
        0,
        self,
        scopeContext,
        0,
        0);
    return 1;
}
