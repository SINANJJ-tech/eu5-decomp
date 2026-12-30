#include "ChangeDialectEffect_Execute.h"

// Looks up a culture from the tagged parameter and checks whether it is valid.
// When valid, evaluates and looks up the new dialect object and assigns it if valid; otherwise formats a diagnostic message into the buffer and reports the error.
extern "C" EU5_ABI void ChangeDialectEffect_Execute(CChangeDialectEffect* self, TaggedValue** tagged) // GUESS: executes dialect change effect
{
    TaggedValue* current = *tagged;
    int value = kInvalidDialectTargetId;
    if (current->tag == kDialectTargetTag) {
        value = current->value;
    }

    EffectBuffer buffer;
    buffer.value = value;

    Culture* target = ResolveCulture(&buffer);
    bool isTargetValid = target->vtable[1](target);

    if (isTargetValid) {
        ScopeExpression_Evaluate(&self->unknown_50, &buffer, tagged, &self->unknown_10, 0, 0);

        DialectObject* dialect = LookupDialectObject(&buffer);
        bool isDialectValid = dialect->vtable[0](dialect);
        if (isDialectValid) {
            target->dialect = dialect;
        }
    } else {
        buffer.status = 0;
        int written = FormatString(&buffer, kEffectBufferSize, kInvalidScopeFormat, kDialectErrorArgument);
        buffer.status = (written < kMaxErrorMessageLength) ? written : kMaxErrorMessageLength;

        ErrorReportArgs args;
        args.buffer = &buffer;

        int measured = MeasureString(&buffer);
        args.messageLength = measured;
        args.flag = 0;

        ReportEffectError(self, &args);
    }
}
