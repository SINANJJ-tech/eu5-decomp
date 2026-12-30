#include "IfEffect_Execute.h"

// Evaluates the effect's condition trigger against the given context.
// If true, executes each child effect in order; otherwise invokes the virtual execute method on the else branch when present.
extern "C" void EU5_ABI IfEffect_Execute(CIfEffect* self, void* context) // GUESS: executes conditional effect branch or else branch
{
    constexpr unsigned int kExecuteElseVtableIndex = 0xB8 / 8;

    if (Trigger_Evaluate(self->conditionTrigger, context, 0)) {
        long long count = self->childEffectCount;
        if (count != 0) {
            void** effects = self->childEffects;
            for (long long i = 0; i != count; ++i) {
                Effect_Execute(effects[i], context);
            }
        }
    } else {
        ElseBranchObject* elseBranch = self->elseBranch;
        if (elseBranch != nullptr) {
            ExecuteElseFn executeElse = reinterpret_cast<ExecuteElseFn>(elseBranch->vtable[kExecuteElseVtableIndex]);
            return executeElse(elseBranch, context);
        }
    }
}
