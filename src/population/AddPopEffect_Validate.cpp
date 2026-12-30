#include "AddPopEffect_Validate.h"

static unsigned char validateField(AddPopEffect& effect, EffectField& field, const char* key, unsigned int length, ValidationArgs& args) {
    constexpr unsigned char kExternalStringFlag = 0x80;
    constexpr unsigned int kInlineLengthMask = 0x0fu;

    const SmallString* text = SourceRef_ResolveName(&effect.source);
    unsigned char tag = reinterpret_cast<const unsigned char*>(text)[15];
    args.source = (tag & kExternalStringFlag)
        ? StringView{text->external.data, text->external.size, false}
        : StringView{text->inlineData, tag & kInlineLengthMask, false};
    args.key = StringView{key, length, false};
    return EffectField_Validate(&field, &args.key, &args.source, &effect.context);
}

// Validates the type, religion, and culture fields of the add-pop effect in order, resolving the source name for each check.
// Returns zero on the first field that fails validation, or the result of the final culture validation.
extern "C" EU5_ABI unsigned char AddPopEffect_Validate(AddPopEffect* effect) { // GUESS: validates the type, religion, and culture fields of the effect
    constexpr unsigned int kTypeKeyLength = 4;
    constexpr unsigned int kReligionKeyLength = 8;
    constexpr unsigned int kCultureKeyLength = 7;

    ValidationArgs typeArgs;
    ValidationArgs religionArgs;
    ValidationArgs cultureArgs;

    if (!validateField(*effect, effect->type, kTypeKey, kTypeKeyLength, typeArgs)) {
        return 0;
    }
    if (!validateField(*effect, effect->religion, kReligionKey, kReligionKeyLength, religionArgs)) {
        return 0;
    }
    return validateField(*effect, effect->culture, kCultureKey, kCultureKeyLength, cultureArgs);
}
