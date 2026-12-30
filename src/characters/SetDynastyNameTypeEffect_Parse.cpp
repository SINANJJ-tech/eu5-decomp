#include "SetDynastyNameTypeEffect_Parse.h"

static DynastyNameType nameTypeForToken(int tokenId) {
    constexpr int kUnknownTokenId1 = 0x27f6;
    constexpr int kUnknownTokenId2 = 0x3a54;
    constexpr int kUnknownTokenId3 = 0x2e0b;
    constexpr int kUnknownTokenId4 = 0x2e0c;
    constexpr int kUnknownTokenId5 = 0x36dc;

    switch (tokenId) {
        case kUnknownTokenId1: return DynastyNameType::Type1;
        case kUnknownTokenId2: return DynastyNameType::Type2;
        case kUnknownTokenId3: return DynastyNameType::Type3;
        case kUnknownTokenId4: return DynastyNameType::Type4;
        case kUnknownTokenId5: return DynastyNameType::Type5;
        default: return DynastyNameType::Default;
    }
}

// Copies the token text (or an empty string when its length is zero) into the effect's stored text.
// Maps the token identifier to a dynasty name mode, stores it on the effect, and returns true.
extern "C" EU5_ABI bool SetDynastyNameTypeEffect_Parse(SetDynastyNameTypeEffect* effect, const ParseToken* token) { // GUESS: parses a token into the dynasty name type effect
    StoredText_Assign(&effect->text, token->textLength ? token->text : kEmptyString);
    effect->nameType = nameTypeForToken(token->id);
    return true;
}
