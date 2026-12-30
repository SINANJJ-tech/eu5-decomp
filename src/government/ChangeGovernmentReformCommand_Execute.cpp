#include "ChangeGovernmentReformCommand_Execute.h"

// Resolves the command's country and checks whether the government reform change can proceed.
// Returns zero if the check fails; otherwise applies the change and returns its result code.
extern "C" EU5_ABI unsigned int ChangeGovernmentReformCommand_Execute(CChangeGovernmentReformCommand* self, void* context) // GUESS: validates and executes the government reform change command
{
    void* firstParam = self->unknown_28;
    void* secondParam = self->unknown_30;

    void* country = Country_ResolveById(&self->countryRef);

    if (!GovernmentReform_CanChange(country, secondParam, context)) {
        return 0;
    }

    return GovernmentReform_ApplyChange(country, firstParam, secondParam, &self->unknown_38, context);
}
