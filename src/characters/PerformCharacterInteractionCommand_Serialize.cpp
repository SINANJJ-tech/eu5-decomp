#include "PerformCharacterInteractionCommand_Serialize.h"

constexpr unsigned int kTagHeapFlag = 0x80u; // GUESS: high bit indicating heap-backed storage
constexpr unsigned int kTagInlineLengthMask = 0x0Fu; // GUESS: low nibble mask for inline length
constexpr unsigned int kUnknownTokenTarget = 0x2D64u; // GUESS: target field token
constexpr unsigned int kAssignToken = 0x1u; // GUESS: stands between a key and its value
constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

// Serializes the command payload and resolves the target's inline or heap-backed
// reference into a pointer and length pair. It then writes the target entry with
// its field tokens and returns the result of the closing token write.
extern "C" EU5_ABI unsigned long long PerformCharacterInteractionCommand_Serialize(CPerformCharacterInteractionCommand* command, InteractionContext* context) {
    SerializeCommandPayload(context, &command->payload);

    TaggedReference* ref = command->target;
    void* outData;
    unsigned int outLength;
    if ((ref->tag & kTagHeapFlag) == 0u) {
        outData = reinterpret_cast<void*>(&ref->heapPtr);
        outLength = ref->tag & kTagInlineLengthMask;
    } else {
        outLength = ref->length;
        outData = ref->heapPtr;
    }

    PassedReference passed;
    passed.data = outData;
    passed.length = outLength;
    passed.flag = 0;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownTokenTarget);
    Serializer_WriteToken(context, kAssignToken);
    Writer_WriteString(context, &passed, 0u);

    return Serializer_WriteToken(context, kEndEntryToken);
}
