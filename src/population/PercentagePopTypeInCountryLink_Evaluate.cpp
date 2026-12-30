#include "PercentagePopTypeInCountryLink_Evaluate.h"

namespace {

constexpr unsigned short kCountryScopeKind = 8; // GUESS: scope kind for a country
constexpr unsigned short kNumberScopeKind = 2; // GUESS: scope kind for a numeric value
constexpr long long kFixedPointScale = 100000; // GUESS: fixed-point scaling factor
constexpr long long kMaxSignedValue = 0x7FFFFFFFFFFFFFFFLL; // GUESS: maximum signed 64-bit integer
constexpr unsigned int kInvalidPopTypeTextLength = 16; // GUESS: byte length of invalid pop type text

unsigned long long ComputeScaledShare(long long part, long long total) {
    constexpr long long kSafeLimit = kMaxSignedValue / kFixedPointScale;
    if (!total) {
        return 0xFFFFFFFFu;
    }
    if (part >= -kSafeLimit && part <= kSafeLimit) {
        return (part * kFixedPointScale) / total;
    }
    if (total >= kFixedPointScale * kFixedPointScale ||
        total <= -kFixedPointScale * kFixedPointScale) {
        return part / (total / kFixedPointScale);
    }

    const long long bulk = (part / kFixedPointScale) * kFixedPointScale;
    const long long tail = part - bulk;
    unsigned long long result = static_cast<unsigned long long>(bulk / total) * kFixedPointScale;
    result += ((bulk % total) * kFixedPointScale) / total;
    return result + (tail * kFixedPointScale) / total;
}

} // namespace

// Resolves the current country scope and checks whether the argument pop type is valid.
// If valid, computes the scaled ratio of that pop type to the country's total population
// and writes it as a numeric scope; otherwise reports a diagnostic unless suppressed.
extern "C" EU5_ABI Scope* PercentagePopTypeInCountryLink_Evaluate(
    CPercentagePopTypeInCountryLink*, Scope* out, LinkContext* context) { // GUESS: evaluates pop type share in country
    volatile Scope* result = out;
    result->header = 0;
    result->value = 0;

    Scope* current = context->current;
    EvalScratch scratch;
    scratch.id = current->kind == kCountryScopeKind ? static_cast<unsigned int>(current->value) : ~0u;
    Country* country = Country_ResolveById(&scratch.id);
    PopType* type = context->argument->type;
    if (type->methods->isValid(type)) {
        scratch.count = 0;
        CountPopTypeInCountry(country, &scratch.count, type);
        Statistics* stats = country->stats;
        if (!stats) {
            stats = gDefaultStatistics;
        }
        unsigned long long ratio = ComputeScaledShare(static_cast<long long>(scratch.count), stats->total);
        result->kind = kNumberScopeKind;
        result->value = ratio;
    } else if (!context->diagnostics.suppressed && !context->quiet) {
        scratch.message.length = kInvalidPopTypeTextLength;
        ErrorMessage& message = scratch.message;
        for (unsigned int i = 0; i < kInvalidPopTypeTextLength; ++i) {
            message.text[i] = kInvalidPopTypeMessage[i];
        }
        message.text[kInvalidPopTypeTextLength] = 0;
        StringView view{message.text, MeasureString(message.text), 0};
        ReportLinkError(&view, &context->diagnostics, 1);
    }
    return out;
}
