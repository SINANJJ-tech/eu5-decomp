#include "LastValidRulerLink_Resolve.h"

static void reportInvalidCountry(CLastValidRulerLink* link, LinkContext* context) {
    constexpr unsigned int kBufferCapacity = 512u;
    constexpr int kMaxMessageLength = 511;
    constexpr unsigned int kErrorSeverity = 1u;

    NameTable* names = gNameTable;
    NameEntry* name = names->lookup(link->nameIndex);
    if (!context->isSuppressed && !context->isQuiet) {
        DiagnosticBuffer message;
        message.length = 0;
        int size = FormatString(message.buffer, kBufferCapacity, kInvalidCountryFormat, name->data());
        message.length = size < kMaxMessageLength ? size : kMaxMessageLength;
        StringView view{message.buffer, MeasureString(message.buffer), 0};
        ReportLinkError(&view, context->diagnostic, kErrorSeverity);
    }
}

// If the current scope is a country, resolves it and verifies its validity; when
// invalid, reports a diagnostic unless suppressed. Otherwise queries the country's
// government (or fallback government on failed recheck) for the last ruler and writes the resulting scope to out.
extern "C" EU5_ABI Scope* LastValidRulerLink_Resolve(
    CLastValidRulerLink* link,
    Scope* out,
    LinkContext* context) {
    constexpr unsigned short kCountryScopeKind = 8;
    constexpr unsigned short kCharacterScopeKind = 11;

    Scope* current = context->current;
    unsigned short kind = 0;
    ObjectId rulerId = 0;
    if (current->kind == kCountryScopeKind) {
        ObjectId key = static_cast<ObjectId>(current->value);
        Country* country = Country_ResolveById(&key);
        if (!country->validity.check()) {
            reportInvalidCountry(link, context);
        } else {
            Government* government = country->validity.check()
                ? &country->government
                : gFallbackGovernment;
            rulerId = GetLastRuler(government)->id;
            kind = kCharacterScopeKind;
        }
    }

    volatile Scope* result = out;
    result->kind = kind;
    result->flags = 0;
    result->value = rulerId;
    return out;
}
