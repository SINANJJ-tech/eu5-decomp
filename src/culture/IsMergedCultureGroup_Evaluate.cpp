#include "IsMergedCultureGroup_Evaluate.h"

// Extracts a culture group ID from the trigger scope and resolves the corresponding culture group object.
// If the culture group is invalid and error reporting is not suppressed, formats and reports an error using the trigger name.
// Returns 1 if the culture group's merged data pointer is non-null, or 0 otherwise.
extern "C" EU5_ABI unsigned char IsMergedCultureGroup_Evaluate(
    CIsMergedCultureGroup* self,
    TriggerContext* context) // GUESS: checks whether scoped culture group is merged
{
    MessageBufferBlock block;
    ErrorStringView triggerNameView;
    ErrorStringView messageView;

    ScopeValue* scope = context->scope;
    if (scope->type == kCultureGroupScopeType) {
        block.cultureGroupId = scope->value;
    } else {
        block.cultureGroupId = kInvalidCultureGroupId;
    }

    CultureGroup* cultureGroup = ResolveCultureGroup(&block.cultureGroupId);

    unsigned char isValid = cultureGroup->vtable->isValid(cultureGroup);
    if (isValid == 0 && context->suppressError == 0) {
        block.formattedLength = 0;
        int formatResult = FormatString(
            reinterpret_cast<char*>(&block.cultureGroupId),
            kErrorBufferCapacity,
            kInvalidScopeFormat,
            kScopeLabel);
        int clamped = formatResult;
        if (clamped >= kErrorBufferMaxLength) {
            clamped = kErrorBufferMaxLength;
        }
        block.formattedLength = clamped;

        int messageLength = MeasureString(&block.cultureGroupId);
        messageView.data = &block.cultureGroupId;
        messageView.length = messageLength;
        messageView.ownedFlag = 0;

        void* errorTarget = self->vtable->getErrorTarget(self);

        SmallString* rawName = GetTriggerName(&self->nameStorage);
        unsigned char flagByte = rawName->flags;
        if ((flagByte & kSmallStringHeapFlag) != 0) {
            int length = rawName->heapLength;
            void* data = rawName->heapPtr;
            triggerNameView.data = data;
            triggerNameView.length = length;
        } else {
            triggerNameView.data = rawName;
            triggerNameView.length = flagByte & kSmallStringInlineLengthMask;
        }
        triggerNameView.ownedFlag = 0;

        ReportTriggerError(&triggerNameView, errorTarget, &messageView);
    }
    return cultureGroup->mergedData != nullptr ? 1 : 0;
}
