#include "CreateDynastyEffect_Execute.h"

inline bool isRandomKeyword(const char* name) {
    const char* keyword = kRandomDynastyKeyword;
    const CompareLimits limits = gStringCompareLimits;
    Address left = reinterpret_cast<Address>(name) & limits.mask;
    Address right = reinterpret_cast<Address>(keyword) & limits.mask;
    unsigned short offset = static_cast<unsigned short>(left > right ? left : right);
    while (offset <= limits.lastSafeStart) {
        for (unsigned i = 0; i < 16; ++i) {
            if (name[i] != keyword[i]) return false;
            if (!name[i]) return true;
        }
        name += 16;
        keyword += 16;
        offset = static_cast<unsigned short>(offset + 16);
    }
    return CompareStrings(name, keyword) == 0;
}

// Extracts the inline or external dynasty name from the effect and compares it against the random keyword.
// If the name is not the random keyword, passes it to the dynasty name validation callback with an empty second view.
extern "C" EU5_ABI void CreateDynastyEffect_Execute(const CreateDynastyEffect* effect) {
    constexpr Byte kExternalTextFlag = 0x80;
    constexpr unsigned kInlineSizeMask = 15u;

    const DynastyName& name = effect->name;
    Byte tag = reinterpret_cast<const Byte*>(&name)[15];
    bool isExternal = (tag & kExternalTextFlag) != 0;
    const char* data = isExternal ? name.external.data : name.inlineStorage;
    if (isRandomKeyword(data)) return;

    TextView supplied{data, isExternal ? name.external.size : tag & kInlineSizeMask, false};
    TextView missing{nullptr, 0, true};
    ValidateDynastyName(&supplied, &missing, 0, 0);
}
