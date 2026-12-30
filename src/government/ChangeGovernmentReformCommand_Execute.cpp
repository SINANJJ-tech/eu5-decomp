#include "ChangeGovernmentReformCommand_Execute.h"

// Resolves the command's target and checks whether the government reform change can proceed.
// Returns zero if the check fails; otherwise applies the change and returns its result code.
extern "C" EU5_ABI unsigned int ChangeGovernmentReformCommand_Execute(CChangeGovernmentReformCommand* self, void* context) // GUESS: validates and executes the government reform change command
{
    void* firstParam = self->unknown_28;
    void* secondParam = self->unknown_30;

    void* target = Country_ResolveById(&self->unknown_20);

    if (!GovernmentReform_CanChange(target, secondParam, context)) {
        return 0;
    }

    return GovernmentReform_ApplyChange(target, firstParam, secondParam, &self->unknown_38, context);
}
