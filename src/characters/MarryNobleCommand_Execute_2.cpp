#include "MarryNobleCommand_Execute_2.h"

// Resolves both character handles from the command and validates each character via
// its virtual validity check. If both are valid, resolves the first character's owner
// and forwards the owner, both characters, and context to the marriage helper.
extern "C" EU5_ABI unsigned long long MarryNobleCommand_Execute_2(
    CMarryNobleCommand* command, void* context) { // GUESS: validates characters and executes marriage
    Character* firstNoble = Character_ResolveById2(&command->firstNobleHandle);
    Character* secondNoble = Character_ResolveById2(&command->secondNobleHandle);

    if (!firstNoble->vtable->isValid(firstNoble)) {
        return 0;
    }

    if (!secondNoble->vtable->isValid(secondNoble)) {
        return 0;
    }

    OwnerObject* owner = Country_ResolveById(&firstNoble->ownerRef);
    return ExecuteMarryNoble(owner, firstNoble, secondNoble, context);
}
