#include "ConstructUnitTemplateCommand_Clone.h"

// Allocates a new CConstructUnitTemplateCommand, throwing a bad_alloc exception
// if allocation fails. Copies the base fields and payload, sets both virtual table
// pointers, and stores the new pointer in outClone before returning it.
extern "C" EU5_ABI OwnedCommandPtr* ConstructUnitTemplateCommand_Clone( // GUESS: allocates and clones command
    const CConstructUnitTemplateCommand* self,
    OwnedCommandPtr* outClone) {
    CConstructUnitTemplateCommand* const clone =
        static_cast<CConstructUnitTemplateCommand*>(
            AllocateMemory(sizeof(CConstructUnitTemplateCommand)));

    if (clone == nullptr) {
        StdBadAlloc badAlloc{
            kBadAllocVtable,
            kBadAllocMessage,
            0,
            {0, 0, 0, 0, 0, 0, 0},
        };
        CxxThrowException(&badAlloc, kBadAllocThrowInfo);
        for (;;) {
        }
    }

    clone->baseFields = self->baseFields;
    clone->primaryVtable = kConstructUnitTemplateCommandPrimaryVtable;
    clone->secondaryVtable = kConstructUnitTemplateCommandSecondaryVtable;
    clone->commandPayload = self->commandPayload;

    outClone->ptr = clone;
    return outClone;
}
