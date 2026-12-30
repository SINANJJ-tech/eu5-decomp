#pragma once
#include "../common/abi.h"

struct TextRef { // GUESS: non-owning string view passed to tutorial helpers
    const char* data; // +0x00 // GUESS: pointer to character buffer
    unsigned int length; // +0x08 // GUESS: string length in bytes
    unsigned char tag; // +0x0C // GUESS: string encoding or ownership tag
    unsigned char pad0[3];
};

struct TutorialLessonFrame { // GUESS: stack frame holding report code and text reference
    unsigned int reportCode; // +0x00 // GUESS: diagnostic code for missing service
    unsigned char pad0[4];
    TextRef text; // +0x08 // GUESS: message or lesson name reference
};

struct SmallString { // GUESS: small-buffer-optimized string storage
    const char* heapData; // +0x00 // GUESS: heap buffer pointer when heap flag is set
    unsigned int heapLength; // +0x08 // GUESS: length in bytes when heap flag is set
    unsigned char pad0[3];
    unsigned char flags; // +0x0F // GUESS: bit 7 indicates heap storage; low nibble is inline length
};

struct CStartTutorialLessonCommand {
    char pad0[0x20];
    SmallString lessonName; // +0x20 // GUESS: name of the tutorial lesson to start
};

struct CTutorialService; // GUESS: tutorial service singleton

extern "C" volatile unsigned int gTutorialCommandGuard; // GUESS: nonzero flag that blocks command execution
extern "C" CTutorialService* gTutorialServiceSlot; // GUESS: global slot holding tutorial service pointer
extern "C" const char kMissingTutorialServiceMessage[]; // GUESS: error message when tutorial service is null

extern "C" EU5_ABI CTutorialService** GetTutorialServiceSlot(CTutorialService** slot); // GUESS: returns pointer to tutorial service instance slot
extern "C" EU5_ABI void ReportMissingService(unsigned int severity, unsigned int category, TextRef* message, unsigned int reserved, unsigned int code); // GUESS: reports a missing service diagnostic
extern "C" EU5_ABI unsigned int StartTutorialLesson(CTutorialService* service, TextRef* lessonName); // GUESS: starts the named tutorial lesson on the service

extern "C" EU5_ABI unsigned int StartTutorialLessonCommand_Execute(CStartTutorialLessonCommand* command); // GUESS: executes the start tutorial lesson command
