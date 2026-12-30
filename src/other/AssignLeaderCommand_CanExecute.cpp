#include "AssignLeaderCommand_CanExecute.h"

inline unsigned char IsObjectValid(void* object)
{
    ValidatableVtable* vtable = *reinterpret_cast<ValidatableVtable**>(object);
    return vtable->isValid(object);
}

// Resolves the target unit and leader, verifying unit validity, date threshold,
// and absence of an active unit restriction. If the leader is invalid, returns
// the inverted restriction validity; otherwise performs the full assignment
// check and returns 1 when the check returns 0.
extern "C" EU5_ABI unsigned char AssignLeaderCommand_CanExecute(CAssignLeaderCommand* self)
{
    UnitData* unit = Unit_ResolveById(&self->unitId);
    if (!IsObjectValid(unit)) {
        return 0;
    }

    void* leader = Character_ResolveById2(&self->leaderId);
    if (!IsObjectValid(leader)) {
        GlobalDateState* globalState = gGameState;
        if (unit->lockedUntilValue >= globalState->currentValue) {
            return 0;
        }
        void* restriction = ResolveStatusObject(&unit->restrictionRef);
        unsigned char isRestricted = IsObjectValid(restriction);
        return static_cast<unsigned char>(isRestricted ^ 1u);
    }

    if (!IsObjectValid(leader)) {
        return 0;
    }

    GlobalDateState* globalState = gGameState;
    if (unit->lockedUntilValue >= globalState->currentValue) {
        return 0;
    }

    void* restriction = ResolveStatusObject(&unit->restrictionRef);
    if (IsObjectValid(restriction)) {
        return 0;
    }

    int checkResult = CheckLeaderAssignment(unit, leader, 0, 0, 0, 1);
    return checkResult == 0 ? 1 : 0;
}
