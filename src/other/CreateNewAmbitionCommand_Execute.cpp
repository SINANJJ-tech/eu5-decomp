#include "CreateNewAmbitionCommand_Execute.h"

// Checks whether the ambition can be created using the manager pointer, an inner subobject at offset 0x30, the command payload, and the target.
// If validation fails, returns 0; otherwise reloads the manager pointer and invokes the ambition creation helper.
extern "C" unsigned int EU5_ABI CreateNewAmbitionCommand_Execute(CCreateNewAmbitionCommand* self, void* target)
{
    constexpr unsigned int kManagerSubObjectOffset = 0x30u;

    void* manager = self->manager;
    bool canCreate = CanCreateAmbition(
        manager,
        false,
        static_cast<char*>(manager) + kManagerSubObjectOffset,
        self->payload,
        target);
    if (!canCreate)
    {
        return 0;
    }
    return CreateAmbition(self->manager, self->payload, true, target);
}
