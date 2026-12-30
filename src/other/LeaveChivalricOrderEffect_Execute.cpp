#include "LeaveChivalricOrderEffect_Execute.h"

constexpr unsigned short kExpectedRequestKind = 0x000Bu;
constexpr int kInvalidTargetValue = -1;
constexpr unsigned int kUnknownNotifyCode = 0x00007FFFu;

// Extracts a target identifier from the request when its kind matches, resolves
// the character, and checks whether it can leave its chivalric
// order. If allowed, replaces the character's order pointer with the global
// default value and notifies the character.
extern "C" void EU5_ABI LeaveChivalricOrderEffect_Execute(CLeaveChivalricOrderEffect*, EffectRequest** requestPtr) // GUESS: executes the leave chivalric order effect
{
    EffectRequest* req = *requestPtr;

    int value = kInvalidTargetValue;
    if (req->kind == kExpectedRequestKind) {
        value = req->value;
    }

    OrderLookupArg arg;
    arg.value = value;

    Character* character = Character_ResolveById(&arg);

    EffectTarget* target = character->target;
    if (target == nullptr) {
        return;
    }

    void* defaultOrder = gDefaultChivalricOrder;
    bool ok = target->vtable->canLeaveOrder(target);
    if (!ok) {
        return;
    }

    EffectTarget* currentTarget = character->target;
    if (currentTarget == nullptr) {
        currentTarget = gFallbackCharacterStats;
    }
    currentTarget->chivalricOrder = defaultOrder;

    NotifyCharacterStateChanged(character, kUnknownNotifyCode);
}
