#include "ProposeResolutionCommand_Serialize.h"

// Writes the command's embedded payload to the proposal context, then checks if its resolution state is non-null and passes its virtual query.
// When active, extracts either the heap-backed or inline data pointer and length from the state and writes the resolution section tokens and descriptor to the context.
extern "C" void EU5_ABI ProposeResolutionCommand_Serialize(CProposeResolutionCommand* command, ProposalContext* context) // GUESS: serializes the propose-resolution command into the context
{
    constexpr unsigned char kHeapStorageMask = 0x80;
    constexpr unsigned char kInlineLengthMask = 0x0F;
    constexpr unsigned long long kTypeToken = 0xE1; // "type" in the game's token table
    constexpr unsigned long long kEndEntryToken = 0x10; // GUESS: ends an entry

    SerializeCommandPayload(context, &command->payload);

    ResolutionState* state = command->resolutionState;
    if (!state) {
        return;
    }

    if (!state->vtable->query(state)) {
        return;
    }

    state = command->resolutionState;
    unsigned char flags = state->storageFlags;
    ResolutionInfo info;
    if (flags & kHeapStorageMask) {
        unsigned int length = state->length;
        unsigned long long pointer = state->dataOrPointer;
        info.pointer = pointer;
        info.length = length;
    } else {
        info.pointer = reinterpret_cast<unsigned long long>(&state->dataOrPointer);
        info.length = flags & kInlineLengthMask;
    }
    info.flag = 0;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kTypeToken);
    Serializer_WriteToken(context, 1);
    Writer_WriteString(context, &info, 1);
    Serializer_WriteToken(context, kEndEntryToken);
}
