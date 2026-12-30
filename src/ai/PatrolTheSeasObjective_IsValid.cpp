#include "PatrolTheSeasObjective_IsValid.h"

// Initializes a local 32-bit slot from the third argument (defaulting to 0xC000 when zero) and resolves the country.
// Returns 0 if the resolved status at +0x33D0 is neither 0 nor 3; otherwise resolves the country again and reads its sub-state pointer at +0x3340, falling back to a global default if null.
// Returns 1 if the sub-state field at +0x17C is zero, and 0 otherwise.
extern "C" EU5_ABI unsigned char PatrolTheSeasObjective_IsValid( // GUESS: checks whether the patrol objective state is valid
    unsigned long long ownerInstance,
    unsigned long long forwardedArg2,
    unsigned long long forwardedArg3,
    unsigned long long forwardedArg4) {
    (void)ownerInstance;

    constexpr unsigned int kDefaultSlotWord = 0x0000C000u; // GUESS: fallback slot value when low 32 bits of arg3 are zero
    constexpr int kAllowedStatusZero = 0; // GUESS: first permitted status value
    constexpr int kAllowedStatusThree = 3; // GUESS: second permitted status value

    CountrySlot slot;
    unsigned int word = static_cast<unsigned int>(forwardedArg3);
    if (word == 0u) {
        word = kDefaultSlotWord;
    }
    slot.word = word;

    Country* country = Country_ResolveById(&slot, forwardedArg2, forwardedArg3, forwardedArg4);
    int status = country->status;
    if (status != kAllowedStatusZero && status != kAllowedStatusThree) {
        return 0;
    }

    country = Country_ResolveById(&slot, forwardedArg2, forwardedArg3, forwardedArg4);
    CountrySubState* subState = country->subState;
    if (subState == nullptr) {
        subState = gDefaultCountrySubState;
    }
    int blockedFlag = subState->blockedFlag;
    return blockedFlag == 0 ? 1 : 0;
}
