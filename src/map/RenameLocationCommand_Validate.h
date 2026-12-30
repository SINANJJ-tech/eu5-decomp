#pragma once
#include "../common/abi.h"

struct CLocation; // GUESS: location object
struct CRenameLocationCommand;

using LocationCheckFn = unsigned char (EU5_ABI *)(CLocation* location, unsigned int id); // GUESS: virtual location validation callback

struct CLocationVTable { // GUESS: virtual method table for CLocation
    unsigned char pad00[0x60];
    LocationCheckFn checkLocation; // +0x60 // GUESS: validates the location for the given identifier
};

struct CLocation { // GUESS: location object
    CLocationVTable* vptr; // +0x00 // GUESS: virtual table pointer
};

struct CLocationRegistry { // GUESS: registry holding pointers to all locations
    unsigned char pad00[0x150];
    CLocation** locations; // +0x150 // GUESS: array of location pointers
    unsigned char pad158[0x04];
    int count; // +0x15C // GUESS: number of entries in the locations array
};

struct CRenameLocationCommand {
    void* vptr; // +0x00 // GUESS: virtual table pointer
    unsigned char pad08[0x18];
    unsigned short locationId; // +0x20 // GUESS: identifier of the location to rename
    unsigned char pad22[0x0E];
    unsigned int extendedValue; // +0x30 // GUESS: extended length used when the selector high bit is set
    unsigned char pad34[0x03];
    unsigned char selector; // +0x37 // GUESS: packed length and extended-mode flag
};

extern "C" unsigned char EU5_ABI RenameLocationCommand_ValidateBase(CRenameLocationCommand* command); // GUESS: runs base validation for the command
extern "C" CLocationRegistry* gGameState; // GUESS: active global location registry
extern "C" CLocation* gDefaultLocation; // GUESS: fallback location used when lookup fails

extern "C" unsigned char EU5_ABI RenameLocationCommand_Validate(CRenameLocationCommand* command); // GUESS: validates that the rename location command can execute
