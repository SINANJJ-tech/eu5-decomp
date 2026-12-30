#include "EffectNode_Serialize.h"

// Serializes two small-string fields from the effect node into the output context.
// Each string is resolved from either its inline storage or heap pointer based on the high bit of its flags byte.
// Returns the result of the final end-of-field token write.
extern "C" unsigned long long EU5_ABI EffectNode_Serialize(CEffectNode* self, void* context) // GUESS: serializes two string fields of an effect node
{
    constexpr unsigned int kFirstFieldToken = 0x1Au; // GUESS: serializer token
    constexpr unsigned int kSecondFieldToken = 0x59u; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
    constexpr unsigned char kHeapStringMask = 0x80u;
    constexpr unsigned char kInlineLengthMask = 0x0Fu;

    StringSlice slice;

    unsigned char firstFlags = self->firstNameFlags;
    void* firstData;
    unsigned int firstLength;
    if (firstFlags & kHeapStringMask) {
        firstData = self->firstNameData;
        firstLength = self->firstNameLength;
    } else {
        firstData = const_cast<void*>(static_cast<const volatile void*>(&self->firstNameData));
        firstLength = firstFlags & kInlineLengthMask;
    }
    slice.data = firstData;
    slice.length = firstLength;
    slice.flag = 0;

    Serializer_BeginField(context);
    (void)Serializer_WriteToken(context, kFirstFieldToken);
    (void)Serializer_WriteToken(context, kAssignToken);
    Writer_WriteString(context, &slice, 0);
    (void)Serializer_WriteToken(context, kEndEntryToken);

    unsigned char secondFlags = self->secondNameFlags;
    void* secondData;
    unsigned int secondLength;
    if (secondFlags & kHeapStringMask) {
        secondLength = self->secondNameLength;
        secondData = self->secondNameData;
    } else {
        secondData = const_cast<void*>(static_cast<const volatile void*>(&self->secondNameData));
        secondLength = secondFlags & kInlineLengthMask;
    }
    slice.data = secondData;
    slice.length = secondLength;
    slice.flag = 0;

    Serializer_BeginField(context);
    (void)Serializer_WriteToken(context, kSecondFieldToken);
    (void)Serializer_WriteToken(context, kAssignToken);
    Writer_WriteString(context, &slice, 0);

    return Serializer_WriteToken(context, kEndEntryToken);
}
