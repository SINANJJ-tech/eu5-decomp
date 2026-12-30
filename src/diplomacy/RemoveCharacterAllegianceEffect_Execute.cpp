#include "RemoveCharacterAllegianceEffect_Execute.h"

namespace {

Id* getCharacterAllegiance(Character* character) {
    CharacterData* data = character->data ? character->data : gFallbackCharacterStats;
    return &data->allegianceId;
}

void removeRebelSupporter(Rebel* rebel, Id targetId) {
    int kept = 0;
    int size = rebel->supporterCount;
    for (int i = 0; i < size; ++i) {
        Id* ids = rebel->supporters;
        Id id = ids[i];
        if (id == targetId) {
            continue;
        }
        if (kept != i) {
            ids[kept] = id;
            size = rebel->supporterCount;
        }
        ++kept;
    }
    if (kept < size) {
        rebel->supporterCount = kept;
    }
}

} // namespace

// Resolves the current scope's character and validates both the character and its rebel allegiance.
// Removes the character's identifier from the rebel's supporter list in place, then sets the
// character's allegiance to the fallback object's identifier or an invalid identifier if absent.
extern "C" EU5_ABI void RemoveCharacterAllegianceEffect_Execute(void*, Context* context) { // GUESS: executes the remove character allegiance effect
    constexpr unsigned short kCharacterScopeKind = 11;
    Scope* current = context->current;
    Id characterId = current->kind == kCharacterScopeKind ? current->id : ~Id{0};
    Character* character = Character_ResolveById(&characterId);
    if (!character->object.isValid()) {
        return;
    }

    if (!Rebel_ResolveById(getCharacterAllegiance(character))->isValid()) {
        return;
    }

    Rebel* rebel = Rebel_ResolveById2(getCharacterAllegiance(character));
    removeRebelSupporter(rebel, character->object.id);
    Object* replacement = gFallbackAllegiance;
    SetCharacterAllegiance(character, replacement ? replacement->id : ~Id{0});
}
