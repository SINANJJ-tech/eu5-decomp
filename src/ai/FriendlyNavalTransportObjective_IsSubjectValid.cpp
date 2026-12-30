#include "FriendlyNavalTransportObjective_IsSubjectValid.h"

// Checks whether the transport objective subject refers to an eligible object.
// For an active handle with a non-null context, resolves the handle twice to
// verify the object is not rejected and has a positive counter value.
extern "C" EU5_ABI bool FriendlyNavalTransportObjective_IsSubjectValid(
    const CFriendlyNavalTransportObjective* self,
    const void* unusedParam,
    const void* context,
    const ObjectiveSubject* subject) {
    (void)self;
    (void)unusedParam;

    switch (subject->variantTag) {
        case SubjectVariantTag::ActiveHandle: {
            HandleId localHandle = subject->handleId;
            if (context == nullptr) {
                return false;
            }

            const ResolvedObject* firstLookup = Unit_ResolveById(&localHandle);
            if (firstLookup->unknown_a46 != 0) {
                return false;
            }

            const ResolvedObject* secondLookup = Unit_ResolveById(&localHandle);
            return secondLookup->unknown_944 > 0;
        }
        case SubjectVariantTag::InactiveOne:
        case SubjectVariantTag::InactiveTwo:
            return false;
        default:
            AbortOnInvalidTag();
            return false;
    }
}
