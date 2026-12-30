#include "ShatteredRetreatCommand_Clone.h"

// Allocates a new CShatteredRetreatCommand, throwing an allocation failure exception if allocation returns null.
// Copies the command fields, sets both vtable pointers, stores the new pointer into outClone, and returns outClone.
extern "C" EU5_ABI CShatteredRetreatCommand** ShatteredRetreatCommand_Clone( // GUESS: allocates and copies a shattered retreat command
    const CShatteredRetreatCommand* self,
    CShatteredRetreatCommand** outClone) {
    auto* const clone = static_cast<CShatteredRetreatCommand*>(
        AllocateMemory(sizeof(CShatteredRetreatCommand)));

    if (clone == nullptr) {
        BadAllocException err;
        err.doFreeAndPad = 0;
        err.what = kBadAllocMessage;
        err.vtable = kBadAllocVtable;

        CxxThrowException(&err, kBadAllocThrowInfo);
        return nullptr;
    }

    clone->baseFields = self->baseFields;
    clone->primaryVtable = kShatteredRetreatPrimaryVtable;
    clone->secondaryVtable = kShatteredRetreatSecondaryVtable;
    clone->payload = self->payload;
    clone->unknown_40 = self->unknown_40;

    *outClone = clone;
    return outClone;
}
