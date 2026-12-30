#include "EffectNode_Serialize.h"

// Saves the file name and the effect name.
// Each string comes from its inline storage or its heap pointer, depending on the high bit of its flags byte.
// Returns the result of the last token write.
extern "C" unsigned long long EU5_ABI EffectNode_Serialize(CEffectNode* self, void* context) // GUESS: saves the object
{
    constexpr unsigned int kFileToken = 0x1Au; // "file" in the game's token table
    constexpr unsigned int kEffectToken = 0x59u; // "effect" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
    constexpr unsigned char kHeapStringMask = 0x80u;
    constexpr unsigned char kInlineLengthMask = 0x0Fu;

    StringSlice slice;

    unsigned char firstFlags = self->fileFlags;
    void* firstData;
    unsigned int firstLength;
    if (firstFlags & kHeapStringMask) {
        firstData = self->fileData;
        firstLength = self->fileLength;
    } else {
        firstData = const_cast<void*>(static_cast<const volatile void*>(&self->fileData));
        firstLength = firstFlags & kInlineLengthMask;
    }
    slice.data = firstData;
    slice.length = firstLength;
    slice.flag = 0;

    Serializer_BeginField(context);
    (void)Serializer_WriteToken(context, kFileToken);
    (void)Serializer_WriteToken(context, kAssignToken);
    Writer_WriteString(context, &slice, 0);
    (void)Serializer_WriteToken(context, kEndEntryToken);

    unsigned char secondFlags = self->effectFlags;
    void* secondData;
    unsigned int secondLength;
    if (secondFlags & kHeapStringMask) {
        secondLength = self->effectLength;
        secondData = self->effectData;
    } else {
        secondData = const_cast<void*>(static_cast<const volatile void*>(&self->effectData));
        secondLength = secondFlags & kInlineLengthMask;
    }
    slice.data = secondData;
    slice.length = secondLength;
    slice.flag = 0;

    Serializer_BeginField(context);
    (void)Serializer_WriteToken(context, kEffectToken);
    (void)Serializer_WriteToken(context, kAssignToken);
    Writer_WriteString(context, &slice, 0);

    return Serializer_WriteToken(context, kEndEntryToken);
}
