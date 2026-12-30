#include "RemovePopAllegianceEffect_Execute.h"

namespace {

void reportMissingPop(RemovePopAllegianceEffect* effect, Scratch& scratch) {
    scratch.message.length = 0;
    Message& message = scratch.message;
    int size = FormatString(message.text, 512, kInvalidScopeFormat, kPopLabel);
    message.length = size < 511 ? size : 511;
    StringView view{message.text, MeasureString(message.text), 0};
    ReportEffectError(effect, &view);
}

} // namespace

// Resolves the current scope's pop and reports an error if it is invalid.
// If the pop's allegiance group is valid, detaches the pop from it.
// Clears the pop's commitment if nonzero and updates its rating to the recalculated value clamped to [0, 100000].
extern "C" EU5_ABI void RemovePopAllegianceEffect_Execute(RemovePopAllegianceEffect* self, Context* context) { // GUESS: executes the remove pop allegiance effect
    constexpr unsigned short kPopScopeKind = 13;
    const Scope& scope = *context->current;
    Scratch scratch;
    scratch.id = scope.kind == kPopScopeKind ? scope.id : ~Id{0};
    Pop* pop = Pop_ResolveById(&scratch.id);
    if (!pop->vtable->isValid(pop)) {
        return reportMissingPop(self, scratch);
    }

    Allegiance* group = ResolveLinkedObject(&pop->allegianceId);
    if (group->vtable->isValid(group)) {
        DetachPopFromAllegiance(group, pop, 1);
    }

    if (pop->commitment != 0) {
        pop->commitment = 0;
    }
    Amount rawRating;
    RecalculatePopRating(pop, &rawRating, 0);
    constexpr Amount kMaxRating = 100000;
    Amount bounded = rawRating < 0 ? 0 : (rawRating > kMaxRating ? kMaxRating : rawRating);
    if (pop->rating != bounded) {
        pop->rating = bounded;
    }
}
