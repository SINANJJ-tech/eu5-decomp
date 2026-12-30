#include "DiplomaticActionCommandUIClickAction_Execute.h"

// Reads a host pointer stored 0xE0 bytes before the action object and queries it for a target interface.
// If both the interface and its inner target pointer at offset 0x20 are non-null, clears two state flags on the action, dispatches to the target adjusted by 8 bytes, and returns 1; otherwise returns 0.
extern "C" unsigned int EU5_ABI DiplomaticActionCommandUIClickAction_Execute(CDiplomaticActionCommandUIClickAction* self, unsigned int code, void* userData)
{
    constexpr unsigned int kHostBackOffset = 0xE0u;
    constexpr unsigned int kTargetFieldOffset = 0x20u;
    constexpr unsigned int kDispatchTargetOffset = 0x08u;

    void* host = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(self) - kHostBackOffset);
    void* found = LookupHostInterface(host, 0u, &gSourceTypeDescriptor, &gTargetTypeDescriptor, 0u);
    if (found == nullptr)
    {
        return 0u;
    }

    void* target = *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(found) + kTargetFieldOffset);
    if (target == nullptr)
    {
        return 0u;
    }

    self->activeFlag = 0u;
    self->pendingFlag = 0u;

    DispatchClickAction(reinterpret_cast<unsigned char*>(target) + kDispatchTargetOffset, code, userData);
    return 1u;
}
