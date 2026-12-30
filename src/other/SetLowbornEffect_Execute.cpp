#include "SetLowbornEffect_Execute.h"

// Extracts a character ID from the variant when its tag matches, verifies both the character and its current dynasty handle are valid, and removes the character ID from the dynasty's member array.
// Detaches the character from the dynasty and updates the character's dynasty ID to the global default (or -1 if null), triggering a state-change notification if the ID changed.
extern "C" void EU5_ABI SetLowbornEffect_Execute(void* /*context*/, ScriptVariant** variant) // GUESS: removes a character from its dynasty and assigns the default lowborn dynasty
{
    constexpr short kCharacterVariantTag = 0x0B;
    constexpr int kInvalidId = -1;
    constexpr int kUnknownNotifyFlags = 0x7FFF;

    ScriptVariant* entry = *variant;
    int characterId = kInvalidId;
    if (entry->tag == kCharacterVariantTag) {
        characterId = entry->value;
    }

    CharacterObject* character = Character_ResolveById(&characterId);
    if (!reinterpret_cast<ValidityInterface*>(character)->isValid()) {
        return;
    }

    int dynastyIdForCheck = character->dynastyId;
    DynastyHandle* dynastyHandle = Dynasty_ResolveById(&dynastyIdForCheck);
    if (!reinterpret_cast<ValidityInterface*>(dynastyHandle)->isValid()) {
        return;
    }

    int dynastyIdForLookup = character->dynastyId;
    DynastyObject* dynasty = FindDynastyById(&dynastyIdForLookup);
    int count = dynasty->memberCount;
    if (count > 0) {
        int searchValue = character->characterId;
        int* array = dynasty->memberIds;
        int foundIndex = -1;
        for (int i = 0; i < count; ++i) {
            if (array[i] == searchValue) {
                foundIndex = i;
                break;
            }
        }
        if (foundIndex >= 0) {
            unsigned long long remaining = static_cast<unsigned long long>(count - foundIndex - 1) * 4ULL;
            MoveMemory(&array[foundIndex], &array[foundIndex + 1], remaining);
            dynasty->memberCount--;
        }
    }

    DetachCharacterFromDynasty(dynasty, character);

    DefaultDynastyHolder* defaultHolder = gDefaultDynastyHolder;
    if (defaultHolder) {
        int newDynastyId = defaultHolder->dynastyId;
        if (character->dynastyId != newDynastyId) {
            character->dynastyId = newDynastyId;
            NotifyCharacterStateChanged(character, kUnknownNotifyFlags);
        }
    } else {
        if (character->dynastyId != kInvalidId) {
            character->dynastyId = kInvalidId;
            NotifyCharacterStateChanged(character, kUnknownNotifyFlags);
        }
    }
}
