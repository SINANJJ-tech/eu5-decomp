#include "SetCharacterAsDesignedHeirEffect_Validate.h"

namespace {

constexpr unsigned int kTargetKeyLength = 6u; // GUESS: byte length of target key string
constexpr unsigned char kSsoHeapModeMask = 0x80u; // GUESS: bit flag indicating heap-allocated SSO string
constexpr unsigned char kSsoInlineLengthMask = 0x0Fu; // GUESS: mask for inline SSO string length

} // namespace

// Binds the target key on the effect's embedded subobject and checks whether a target
// name is present. When a target name is non-empty, verifies that the target object
// is non-null and passes its virtual validity check, returning 0 on failure.
extern "C" EU5_ABI unsigned int SetCharacterAsDesignedHeirEffect_Validate(
    CSetCharacterAsDesignedHeirEffect* self) { // GUESS: binds and validates effect target
    TargetKeyView key{};
    key.data = kTargetLabel;
    key.length = kTargetKeyLength;
    key.flag = 0u;

    const unsigned int result = BindEffectParameter(&self->targetBinding, self, &key);

    const unsigned char ssoTag = self->targetNameSsoTag;
    const bool hasTargetName =
        ((ssoTag & kSsoHeapModeMask) != 0u)
            ? (self->targetNameHeapLength != 0u)
            : ((ssoTag & kSsoInlineLengthMask) != 0u);

    if (!hasTargetName) {
        return result;
    }

    TargetObject* target = self->targetObject;
    if (target == nullptr) {
        return 0u;
    }

    if (target->vtable->isValid(target) == 0u) {
        return 0u;
    }

    return result;
}
