#include "ChangeChildEducationCommand_Execute.h"

// Resolves the target child from the command and checks its validity.
// If valid, resolves the child's owner by ID and delegates the education change with the stored value and context.
extern "C" EU5_ABI bool ChangeChildEducationCommand_Execute( // GUESS: executes child education change command
    CChangeChildEducationCommand* self,
    void* context) {
    ChildObject* child = Character_ResolveById2(&self->childRef);
    if (!child->vtable->isValid(child)) {
        return false;
    }

    void* educationValue = self->educationValue;
    unsigned int ownerIdCopy = child->ownerId;
    OwnerObject* owner = Country_ResolveById(&ownerIdCopy);
    return ApplyChildEducationChange(owner, child, educationValue, context);
}
