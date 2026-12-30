#pragma once
#include "../common/abi.h"

struct CountryRef { // GUESS: reference to a country
    unsigned long long value; // +0x00 // GUESS: raw handle value
};

struct Country { // GUESS: country object
    char padding_0000[0x33D8];
    unsigned int mode; // +0x33D8 // GUESS: country mode
};

struct CommandTarget; // GUESS: target entity taking the decision

struct CommandTargetVTable { // GUESS: virtual table for command target
    bool (EU5_ABI *isHuman)(CommandTarget* target); // +0x00 // GUESS: returns true if target is human-controlled
};

struct CommandTarget { // GUESS: target entity taking the decision
    CommandTargetVTable* vtable; // +0x00 // GUESS: virtual table pointer
    char padding_0008[0x3E4];
    int decisionLimit; // +0x3EC // GUESS: upper bound for valid decision index
};

struct ExecutionContext; // GUESS: context passed to decision execution

struct CDecisionTakenCommand {
    char padding_0000[0x20];
    CountryRef countryRef; // +0x20 // GUESS: country taking the decision
    CommandTarget* target; // +0x28 // GUESS: target entity for the decision
    int decisionId; // +0x30 // GUESS: index of the decision to take
};

extern "C" EU5_ABI Country* Country_ResolveById(CountryRef* handle); // GUESS: resolves the country from its reference
extern "C" EU5_ABI unsigned int ExecuteDecision(CommandTarget* target, Country* country, ExecutionContext* context); // GUESS: executes the decision on the target

extern "C" EU5_ABI unsigned int DecisionTakenCommand_Execute(CDecisionTakenCommand* command, ExecutionContext* context); // GUESS: validates mode and decision index before executing decision
