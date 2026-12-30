#pragma once
#include "../common/abi.h"

struct CStartGameCommand {
    char pad00[0x0C];
    unsigned int sender; // +0x0C // GUESS: identifier of the command sender
};

struct StringView { // GUESS: non-owning string view
    const char* data; // +0x00 // GUESS: pointer to character data
    unsigned long long size; // +0x08 // GUESS: length in bytes
};

struct FormatResult { // GUESS: output descriptor from string formatter
    char* out; // +0x00 // GUESS: pointer to end of formatted output
    unsigned long long size; // +0x08 // GUESS: formatted byte count
};

struct FlagState { // GUESS: start-game state record with initialization flag
    char pad00[0x108];
    unsigned char initialized; // +0x108 // GUESS: non-zero once start has been triggered
};

struct GameContext; // GUESS: global game context object

using VirtualStartFn = void (EU5_ABI *)(GameContext* self, unsigned int eventId, unsigned int arg1, unsigned int arg2); // GUESS: virtual method to trigger game start

struct GameContextVTable { // GUESS: virtual method table for GameContext
    void* pad00[0xA0 / 8];
    VirtualStartFn startGame; // +0xA0 // GUESS: virtual start game entry
};

struct GameContext { // GUESS: global game context object
    GameContextVTable* vtable; // +0x00 // GUESS: vtable pointer
    void* subsystem; // +0x08 // GUESS: pointer to start-game subsystem
};

extern "C" const char kStartGameLogFormat[]; // GUESS: format string for start-game log message
extern "C" const char kStartGameLogSource[]; // GUESS: source file name for log call
extern "C" GameContext* gGameContext; // GUESS: global pointer to the game context
extern "C" unsigned char gStartGameParamA; // GUESS: first global parameter passed to state lookup
extern "C" unsigned char gStartGameParamB; // GUESS: second global parameter passed to state lookup

extern "C" void EU5_ABI FormatToBuffer(FormatResult* result, char* out, unsigned long long capacity, const StringView* format, const unsigned int* sender); // GUESS: formats sender ID into a bounded character buffer
extern "C" void EU5_ABI LogMessage(const char* file, unsigned int line, unsigned int nameLength, unsigned int level, const StringView* message); // GUESS: emits a formatted log message
extern "C" void* EU5_ABI DynamicCast(void* subsystem, void* sender, void* arg2, void* arg3, unsigned int flags); // GUESS: retrieves or creates the start-game flag state

extern "C" void EU5_ABI StartGameCommand_Execute(CStartGameCommand* self); // GUESS: logs the start command and triggers game start once
