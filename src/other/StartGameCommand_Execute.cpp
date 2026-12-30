#include "StartGameCommand_Execute.h"

// Formats and logs the command sender, then queries the global game context's subsystem for the start-game state.
// If the returned state is non-null and not yet initialized, marks it initialized and invokes the game context's virtual start method.
extern "C" void EU5_ABI StartGameCommand_Execute(CStartGameCommand* self) // GUESS: logs the start command and triggers game start once
{
    constexpr unsigned long long kLogBufferSize = 0x400;
    constexpr unsigned long long kLogBufferCapacity = 0x3FF;
    constexpr unsigned long long kFormatLength = 0x19;
    constexpr unsigned int kLogLine = 0x234;
    constexpr unsigned int kLogSourceLength = 0x10;
    constexpr unsigned int kLogLevel = 2;
    constexpr unsigned int kUnknownStartGameId = 0x592;

    unsigned int sender = self->sender;
    char buffer[kLogBufferSize];
    StringView formatString;
    formatString.data = kStartGameLogFormat;
    formatString.size = kFormatLength;

    FormatResult result;
    FormatToBuffer(&result, buffer, kLogBufferCapacity, &formatString, &sender);
    *result.out = 0;

    unsigned long long messageSize = result.size < kLogBufferSize ? result.size : kLogBufferSize;
    StringView message;
    message.data = buffer;
    message.size = messageSize;
    LogMessage(kStartGameLogSource, kLogLine, kLogSourceLength, kLogLevel, &message);

    GameContext* globalContext = gGameContext;
    unsigned int flags = 0;
    void* state = DynamicCast(globalContext->subsystem, nullptr, &gStartGameParamA, &gStartGameParamB, flags);
    if (state != nullptr) {
        FlagState* flagState = static_cast<FlagState*>(state);
        if (flagState->initialized == 0) {
            flagState->initialized = 1;
            GameContext* globalAfter = gGameContext;
            if (globalAfter != nullptr) {
                globalAfter->vtable->startGame(globalAfter, kUnknownStartGameId, 0, 0);
            }
        }
    }
}
