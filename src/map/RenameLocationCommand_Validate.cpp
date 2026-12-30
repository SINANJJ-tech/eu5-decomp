#include "RenameLocationCommand_Validate.h"

constexpr unsigned char kExtendedSelectorMask = 0x80u;
constexpr unsigned char kInlineSelectorMask = 0x0Fu;

// Runs base command validation, resolves the target location from the global
// registry (or uses a fallback entry if the registry is null or the identifier
// is zero or out of range), and invokes the location's virtual check. Finally
// returns whether the selected inline or extended value is non-zero.
extern "C" unsigned char EU5_ABI RenameLocationCommand_Validate(CRenameLocationCommand* command) // GUESS: validates that the rename location command can execute
{
    if (RenameLocationCommand_ValidateBase(command) == 0) {
        return 0;
    }

    CLocationRegistry* registry = gGameState;
    CLocation** slot;
    unsigned int id = 0;
    if (registry == nullptr) {
        slot = &gDefaultLocation;
    } else {
        id = command->locationId;
        unsigned int scaled = id * 8u;
        unsigned long long base = reinterpret_cast<unsigned long long>(registry->locations);
        slot = reinterpret_cast<CLocation**>(base + scaled);
        if (registry->count <= static_cast<int>(id)) {
            slot = &gDefaultLocation;
        }
        if (id == 0) {
            slot = &gDefaultLocation;
        }
    }

    CLocation* location = *slot;
    if (location == nullptr) {
        return 0;
    }

    if (location->vptr->checkLocation(location, id) == 0) {
        return 0;
    }

    unsigned char selector = command->selector;
    unsigned int value;
    if ((selector & kExtendedSelectorMask) != 0) {
        value = command->extendedValue;
    } else {
        value = selector & kInlineSelectorMask;
    }
    return static_cast<unsigned char>(value != 0);
}
