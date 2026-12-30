#include "DecisionTakenCommand_Execute.h"

// Resolves the country and returns 0 unless the mode at +0x33D8 has value 2 or 3.
// If the command target reports itself as human via its first virtual slot, verifies that the decision index is non-negative and less than the target's limit at +0x3EC.
// Resolves the country again and forwards the target, resolved country, and context to the decision execution helper.
extern "C" EU5_ABI unsigned int DecisionTakenCommand_Execute(CDecisionTakenCommand* command, ExecutionContext* context) { // GUESS: validates mode and decision index before executing decision
    constexpr unsigned int kModeMask = 0xFFFFFFFEu; // GUESS: mask ignoring low bit of mode
    constexpr unsigned int kExpectedMode = 2u; // GUESS: expected masked mode value

    Country* country = Country_ResolveById(&command->countryRef);
    if ((country->mode & kModeMask) != kExpectedMode) {
        return 0u;
    }

    CommandTarget* target = command->target;
    if (target->vtable->isHuman(target)) {
        int decisionId = command->decisionId;
        if (decisionId < 0) {
            return 0u;
        }
        CommandTarget* checkedTarget = command->target;
        if (decisionId >= checkedTarget->decisionLimit) {
            return 0u;
        }
    }

    Country* resolvedCountry = Country_ResolveById(&command->countryRef);
    CommandTarget* finalTarget = command->target;
    return ExecuteDecision(finalTarget, resolvedCountry, context);
}
