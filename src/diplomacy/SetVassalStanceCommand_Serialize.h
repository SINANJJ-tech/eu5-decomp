#pragma once
#include "../common/abi.h"

struct ExecContext; // GUESS: opaque serialization context
struct StanceHolder; // GUESS: polymorphic object embedded in the stance source

using StanceHolderFn = unsigned long long (EU5_ABI *)(StanceHolder* holder, ExecContext* context); // GUESS: virtual method on stance holder

struct StanceHolderVTable { // GUESS: virtual table for stance holder
    StanceHolderFn unknown_00; // +0x00
    StanceHolderFn serialize; // +0x08 // GUESS: serializes the stance holder
};

struct StanceHolder { // GUESS: polymorphic object embedded in the stance source
    StanceHolderVTable* vtable; // +0x00 // GUESS: virtual table pointer
};

struct StanceDescriptor { // GUESS: descriptor giving byte offset to the stance holder
    unsigned int pad_00;
    int byteOffset; // +0x04 // GUESS: signed byte offset from source base plus 8
};

struct StanceSource { // GUESS: source blob containing an embedded stance holder
    char pad_00[8];
    StanceDescriptor* descriptor; // +0x08 // GUESS: offset descriptor pointer
};

struct CSetVassalStanceCommand {
    char pad_00[0x20];
    unsigned int overlordId; // +0x20 // GUESS: overlord identifier
    unsigned int subjectId; // +0x24 // GUESS: subject identifier
    StanceSource* militaryStance; // +0x28 // GUESS: military stance object
};

static_assert(__builtin_offsetof(CSetVassalStanceCommand, overlordId) == 0x20);
static_assert(__builtin_offsetof(CSetVassalStanceCommand, subjectId) == 0x24);
static_assert(__builtin_offsetof(CSetVassalStanceCommand, militaryStance) == 0x28);
static_assert(__builtin_offsetof(StanceSource, descriptor) == 0x08);
static_assert(__builtin_offsetof(StanceDescriptor, byteOffset) == 0x04);
static_assert(__builtin_offsetof(StanceHolder, vtable) == 0x00);
static_assert(__builtin_offsetof(StanceHolderVTable, serialize) == 0x08);

enum VassalStanceToken : unsigned int { // GUESS: serialization token codes
    kAssignToken = 1u, // GUESS: assignment token
    kEndEntryToken = 0x10u, // GUESS: entry terminator token
    kSubjectToken = 0x912u, // "subject" in the game's token table
    kOverlordToken = 0x2FE0u, // "overlord" in the game's token table
    kMilitaryStanceToken = 0x3CE4u // "military_stance" in the game's token table
};

extern "C" EU5_ABI void Serializer_BeginField(ExecContext* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(ExecContext* context, unsigned int code); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(ExecContext* context, unsigned int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI unsigned long long SetVassalStanceCommand_Serialize(CSetVassalStanceCommand* command, ExecContext* context); // GUESS: saves the object
