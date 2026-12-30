#include "AddFoodEffect_Execute.h"

// Looks up the food target from the argument descriptor and checks its validity through its virtual table.
// If valid, evaluates the food delta, clears the target status flag, and updates the food total clamped between zero and the target cap.
// Otherwise, formats an error message, measures its length and passes it to the error reporter.
extern "C" EU5_ABI void AddFoodEffect_Execute(CAddFoodEffect* self, AddFoodArgs* args) { // GUESS: executes the add food effect
    EffectDescriptor* desc = args->descriptor;
    int targetId = kInvalidTargetId;
    if (desc->tag == kTagFoodTarget) {
        targetId = desc->value;
    }

    MessageFrame frame;
    frame.buffer.value = targetId;

    FoodTarget* target = ResolveSharedObject(&frame.buffer.value);

    bool ok = target->vtable->isValid(target);
    if (ok) {
        long long delta;
        ValueExpression_Evaluate(self->unknown_40, &delta, args, args->unknown_28, self->unknown_10);

        long long current = target->total;
        long long limit = target->cap;
        current += delta;
        target->status = 0;
        long long clamped = (current < limit) ? current : limit;
        target->total = (current >= 0) ? clamped : 0;
    } else {
        frame.length = 0;

        int written = FormatString(reinterpret_cast<char*>(&frame.buffer), kBufferSize, kInvalidScopeFormat, kEffectName_AddFoodEffect);
        frame.length = (written < kMaxMessageLength) ? written : kMaxMessageLength;

        ErrorMessage errorMessage;
        errorMessage.text = reinterpret_cast<char*>(&frame.buffer);
        errorMessage.length = MeasureString(&frame.buffer.value);
        errorMessage.flag = 0;

        ReportEffectError(self, &errorMessage);
    }
}
