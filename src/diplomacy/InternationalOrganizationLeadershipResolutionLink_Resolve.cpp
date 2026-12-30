#include "InternationalOrganizationLeadershipResolutionLink_Resolve.h"

// Zeroes the output structure and checks whether the input scope has tag 0x28.
// If it matches, looks up the object, invokes the virtual getter on its subobject, and writes type code 0x3F and the resulting value to the output.
// Returns the address of the output structure as an integer.
extern "C" EU5_ABI unsigned long long InternationalOrganizationLeadershipResolutionLink_Resolve(void*, LinkOutput* out, LinkInput** in) // GUESS: resolves leadership resolution scope from input scope
{
    constexpr unsigned short kExpectedInputTag = 0x28u;
    constexpr unsigned short kOutputTypeCode = 0x3Fu;

    out->codeFlags.dword = 0;
    out->value = 0;
    LinkInput* input = *in;
    if (input->tag == kExpectedInputTag) {
        int localId = input->value;
        ResolutionObject* object = LookupResolutionObject(&localId, out, in);
        ResolutionSubobject* subobject = &object->subobject;
        ResolutionVirtualFn getResolution = subobject->vptr->getLeadershipResolution;
        ResolutionResult* result = getResolution(subobject, subobject->vptr, in);
        out->codeFlags.parts.code = kOutputTypeCode;
        out->value = static_cast<long long>(result->value);
    }
    return reinterpret_cast<unsigned long long>(out);
}
