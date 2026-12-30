#include "MarryNobleCommand_Execute.h"

// Resolves both noble handles from the command and verifies that each noble is valid.
// If both are valid, resolves the first noble's owner and forwards the owner, both nobles, and context to the marriage helper.
extern "C" EU5_ABI bool MarryNobleCommand_Execute(CMarryNobleCommand* command, void* context) { // GUESS: resolves both nobles and executes the marriage command
    Noble* const firstNoble = Character_ResolveById2(&command->firstNobleHandle);
    Noble* const secondNoble = Character_ResolveById2(&command->secondNobleHandle);

    if (!firstNoble->vtable->isValid(firstNoble)) {
        return false;
    }
    if (!secondNoble->vtable->isValid(secondNoble)) {
        return false;
    }

    NobleOwner* const owner = Country_ResolveById(&firstNoble->ownerRef);
    return ExecuteMarryNoble(owner, firstNoble, secondNoble, context);
}
