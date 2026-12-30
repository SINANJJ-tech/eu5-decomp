#include "AddRebelProgressEffect_Execute.h"

constexpr unsigned short kRebelSourceKind = 0x1E; // GUESS: expected source kind tag
constexpr int kInvalidRebelId = -1; // GUESS: fallback id when kind does not match

// Selects a rebel identifier from the context source when its kind
// matches and looks up the corresponding rebel. It then evaluates the
// progress delta using the effect's target and object subobjects and adds the
// result to the rebel's total.
extern "C" EU5_ABI void AddRebelProgressEffect_Execute(CAddRebelProgressEffect* effect, EffectContext* context) {
    AddRebelProgressFrame frame;

    int selected = kInvalidRebelId;
    if (context->source->kind == kRebelSourceKind) {
        selected = context->source->id;
    }
    frame.selectedId = selected;

    Rebel* rebel = Rebel_ResolveById2(&frame.selectedId);

    frame.fifthArg = &effect->object;
    ValueExpression_Evaluate(
        &effect->target,
        &frame.produced,
        context,
        context->payload,
        frame.fifthArg
    );

    rebel->total += frame.produced;
}
