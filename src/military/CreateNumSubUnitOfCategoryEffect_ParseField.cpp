#include "CreateNumSubUnitOfCategoryEffect_ParseField.h"

// Dispatches script parsing for this effect based on the incoming token ID.
// For the numeric field token it delegates to ParseNumericField; for the
// category field token it builds a string view of the current token and invokes
// the category field's virtual parser.
extern "C" EU5_ABI void CreateNumSubUnitOfCategoryEffect_ParseField(
    CCreateNumSubUnitOfCategoryEffect* self,
    ScriptParseContext* context,
    unsigned int tokenId
) {
    constexpr unsigned int kNumericFieldTokenId = 0x45Au;
    constexpr unsigned int kCategoryFieldTokenId = 0x31Au;

    if (tokenId == kNumericFieldTokenId) {
        return ParseNumericField(&self->numericField, context, 0u);
    }

    if (tokenId != kCategoryFieldTokenId) {
        return;
    }

    void* lookupContext = context->state->lookupContext;

    const unsigned int rawSize = context->tokenSizeWithNul;
    const char* text = nullptr;
    unsigned int textLength = 0u;
    if (rawSize != 0u) {
        text = context->tokenData;
        textLength = rawSize - 1u;
    } else {
        text = kEmptyString;
        textLength = 0u;
    }

    StringView tokenView;
    tokenView.data = text;
    tokenView.length = textLength;
    tokenView.flags = 0u;

    CategoryField* categoryField = &self->categoryField;
    categoryField->vtable->parseFromString(
        categoryField,
        &tokenView,
        &lookupContext
    );
}
