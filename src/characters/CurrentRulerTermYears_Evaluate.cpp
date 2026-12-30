#include "CurrentRulerTermYears_Evaluate.h"

// Resolves the current scope's country and ruler, verifying that the ruler is valid.
// If valid and the computed ruler term in years is non-negative, evaluates the threshold
// expression and compares it against the term length using the configured operator.
extern "C" EU5_ABI unsigned CurrentRulerTermYears_Evaluate(CurrentRulerTermYears* self, Context* context) { // GUESS: evaluates the current ruler term years trigger
    constexpr unsigned short kCountryScopeKind = 8;
    Scope* current = context->current;
    Id countryId = current->kind == kCountryScopeKind ? current->id : ~Id{0};
    Country* country = Country_ResolveById(&countryId);
    Government* government = country->identity.isValid()
        ? &country->government
        : gFallbackGovernment;
    Id rulerId = government->rulerId;
    if (!Character_ResolveById2(&rulerId)->isValid()) {
        return false;
    }

    int years = self->vtable->getYears(self, context);
    if (years < 0) {
        return false;
    }
    void* environment = self->vtable->getEnvironment(self);
    int threshold = EvaluateExpression(&self->threshold, context, 0, environment);
    switch (self->comparison) {
        case kCompareEqual:
        case kCompareEqualAlt: return years == threshold;
        case kCompareGreater: return years > threshold;
        case kCompareLess: return years < threshold;
        case kCompareGreaterOrEqual: return years >= threshold;
        case kCompareLessOrEqual: return years <= threshold;
        case kCompareNotEqual: return years != threshold;
        default: return false;
    }
}
