#include "NumPopTypeInCountryLink_Evaluate.h"

// Resolves the current scope as a country and clears the output scope. If the pop type argument
// is valid, writes the country's population count for that type and marks out as a number scope;
// otherwise reports a diagnostic message unless suppressed or quiet, and returns out.
extern "C" EU5_ABI Scope* NumPopTypeInCountryLink_Evaluate(NumPopTypeInCountryLink*, Scope* out, Context* context) {
    constexpr unsigned short kCountryScope = 8;
    constexpr unsigned short kNumberScope = 2;
    constexpr unsigned kMessageCopyLength = 16;

    Scope* current = context->current;
    unsigned id = current->kind == kCountryScope ? static_cast<unsigned>(current->value) : ~0u;
    Country* country = Country_ResolveById(&id);
    PopType* type = context->argument->type;

    volatile Scope* result = out;
    result->header = 0;
    result->value = 0;
    if (type->vtable->isValid(type)) {
        CountPopTypeInCountry(country, &out->value, type);
        result->kind = kNumberScope;
    } else if (!context->diagnostics.suppressed && !context->quiet) {
        DiagnosticMessage message;
        for (unsigned i = 0; i < kMessageCopyLength; ++i) {
            message.text[i] = kInvalidPopTypeMessage[i];
        }
        message.text[kMessageCopyLength] = 0;
        message.length = kMessageCopyLength;
        TextView view{message.text, MeasureString(message.text), 0};
        ReportLinkError(&view, &context->diagnostics, 1);
    }
    return out;
}
