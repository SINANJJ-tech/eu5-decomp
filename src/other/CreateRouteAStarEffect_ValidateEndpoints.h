#pragma once
#include "../common/abi.h"

struct RouteNode // GUESS: route endpoint descriptor
{
    unsigned char unknown_00[0x1C];
};

struct RouteLabel // GUESS: string view for endpoint label
{
    const char* text;     // +0x00 // GUESS: pointer to label text
    unsigned int length;  // +0x08 // GUESS: label text length in bytes
    unsigned char isEmpty; // +0x0C // GUESS: non-zero when label is empty
    unsigned char padding0[3];
};

struct CCreateRouteAStarEffect
{
    unsigned char padding0[0x40];
    RouteNode startNode;     // +0x40 // GUESS: start endpoint node
    unsigned int startReady; // +0x5C // GUESS: non-zero when start node is set
    unsigned char padding1[0x230];
    RouteNode endNode;       // +0x290 // GUESS: end endpoint node
    unsigned int endReady;   // +0x2AC // GUESS: non-zero when end node is set
};

extern "C" const char kStartEndpointLabel[]; // GUESS: start endpoint label string
extern "C" const char kEndEndpointLabel[]; // GUESS: end endpoint label string

extern "C" EU5_ABI unsigned int BindEffectParameter(RouteNode* node, CCreateRouteAStarEffect* effect, RouteLabel* label); // GUESS: validates a route endpoint node

extern "C" EU5_ABI unsigned int CreateRouteAStarEffect_ValidateEndpoints(CCreateRouteAStarEffect* effect); // GUESS: validates start and end route nodes
