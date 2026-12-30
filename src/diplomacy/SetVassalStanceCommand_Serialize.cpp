#include "SetVassalStanceCommand_Serialize.h"

// Saves the overlord, the subject and the military stance.
// The stance is an embedded object found through an offset, and it writes itself through a virtual method.
// Returns the result of the last token write.
extern "C" EU5_ABI unsigned long long SetVassalStanceCommand_Serialize(CSetVassalStanceCommand* command, ExecContext* context) { // GUESS: saves the object
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kOverlordToken);
    Serializer_WriteToken(context, kAssignToken);

    unsigned int const overlordId = command->overlordId;
    Serializer_WriteUInt32(context, overlordId);
    Serializer_WriteToken(context, kEndEntryToken);
    Serializer_BeginField(context);
    Serializer_WriteToken(context, kSubjectToken);
    Serializer_WriteToken(context, kAssignToken);

    unsigned int const subjectId = command->subjectId;
    Serializer_WriteUInt32(context, subjectId);
    Serializer_WriteToken(context, kEndEntryToken);

    StanceSource* const militaryStance = command->militaryStance;
    StanceDescriptor* const descriptor = militaryStance->descriptor;
    int const byteOffset = descriptor->byteOffset;
    StanceHolder* const holder = reinterpret_cast<StanceHolder*>(
        reinterpret_cast<char*>(militaryStance) + static_cast<long long>(byteOffset) + 8);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kMilitaryStanceToken);
    Serializer_WriteToken(context, kAssignToken);

    StanceHolderVTable* const vtable = holder->vtable;
    vtable->serialize(holder, context);

    return Serializer_WriteToken(context, kEndEntryToken);
}
