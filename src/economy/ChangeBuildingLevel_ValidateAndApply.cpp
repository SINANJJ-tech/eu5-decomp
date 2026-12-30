#include "ChangeBuildingLevel_ValidateAndApply.h"

constexpr unsigned int kOwnerKeyLength = 5u;
constexpr unsigned int kFailureMessageLength = 17u;
constexpr unsigned int kBuildingKeyLength = 8u;
constexpr unsigned char kLongStringMask = 0x80u;
constexpr unsigned char kInlineLengthMask = 0x0Fu;

// Retrieves the context string buffer and checks the embedded subobject's
// virtual predicate to decide whether to mark validation as skipped or validate
// the owner parameter and log on failure. Then applies the building level
// change and returns the bitwise conjunction of the apply and validation flags.
extern "C" unsigned char EU5_ABI ChangeBuildingLevel_ValidateAndApply(CChangeBuildingLevel* self) // GUESS: validates owner context and applies the building level change
{
    ShortStringBuffer* ctx = SourceRef_ResolveName(self->contextSource);

    unsigned char flagsAndLength = ctx->flagsAndLength;
    void* heapData = ctx->heapData;
    unsigned int length = ctx->length;

    StringView ownerKey;
    ownerKey.data = kOwnerKey;
    ownerKey.length = kOwnerKeyLength;
    ownerKey.flags = 0;

    BuildingLevelInner& inner = self->inner;
    unsigned char shouldValidate = inner.vptr->shouldValidate(&inner);

    unsigned char isValid;
    if (!shouldValidate) {
        self->skippedValidation = 1;
        isValid = 1;
    } else {
        ValidationParams params;
        if ((flagsAndLength & kLongStringMask) != 0) {
            params.data = heapData;
            params.length = length;
        } else {
            params.data = ctx;
            params.length = static_cast<unsigned int>(flagsAndLength & kInlineLengthMask);
        }
        params.flags = 0;

        unsigned char validateRet = EffectField_Validate(&inner, &ownerKey, &params, self->validationContext);
        isValid = 1;
        if (!validateRet) {
            StringView failMessage;
            failMessage.data = kValidationErrorText;
            failMessage.length = kFailureMessageLength;
            failMessage.flags = 0;

            ReportEffectError(self, &failMessage);
            isValid = 0;
        }
    }

    StringView buildingKey;
    buildingKey.data = kBuildingKey;
    buildingKey.length = kBuildingKeyLength;
    buildingKey.flags = 0;

    unsigned char applyRet = BindEffectParameter(self->applyTarget, self, &buildingKey);
    return static_cast<unsigned char>(applyRet & isValid);
}
