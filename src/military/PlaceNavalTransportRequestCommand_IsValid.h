#pragma once
#include "../common/abi.h"

struct IndexedEntity; // GUESS: entity stored in indexed table

struct IndexedEntityVTable { // GUESS: virtual table for indexed entity
    unsigned char pad_00[0x60]; // +0x00
    bool (EU5_ABI *isValid)(IndexedEntity* self); // +0x60 GUESS: entity validity predicate
};

static_assert(__builtin_offsetof(IndexedEntityVTable, isValid) == 0x60);

struct IndexedEntity { // GUESS: polymorphic entity referenced by index
    const IndexedEntityVTable* vtable; // +0x00 GUESS: virtual table pointer
};

static_assert(__builtin_offsetof(IndexedEntity, vtable) == 0x00);

struct EntityTableManager { // GUESS: manager holding indexed entity pointer table
    unsigned char pad_00[0x150]; // +0x00
    IndexedEntity** entries; // +0x150 GUESS: pointer array of indexed entities
    unsigned char pad_158[0x04]; // +0x158
    int entryCount; // +0x15C GUESS: signed count of entries in table
};

static_assert(__builtin_offsetof(EntityTableManager, entries) == 0x150);
static_assert(__builtin_offsetof(EntityTableManager, entryCount) == 0x15C);

struct CPlaceNavalTransportRequestCommand {
    unsigned char pad_00[0x24]; // +0x00
    unsigned short firstEntityId; // +0x24 GUESS: first 1-based entity ID
    unsigned short secondEntityId; // +0x26 GUESS: second 1-based entity ID
};

static_assert(__builtin_offsetof(CPlaceNavalTransportRequestCommand, firstEntityId) == 0x24);
static_assert(__builtin_offsetof(CPlaceNavalTransportRequestCommand, secondEntityId) == 0x26);
static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(int) == 4);
static_assert(sizeof(void*) == 8);

extern "C" EntityTableManager* gGameState; // GUESS: global pointer to entity table manager
extern "C" IndexedEntity* gDefaultLocation; // GUESS: fallback entity used when lookup fails

extern "C" EU5_ABI bool PlaceNavalTransportRequestCommand_IsValid(
    const CPlaceNavalTransportRequestCommand* self); // GUESS: validates both referenced entities
