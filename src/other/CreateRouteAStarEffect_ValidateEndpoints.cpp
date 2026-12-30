#include "CreateRouteAStarEffect_ValidateEndpoints.h"

// Validates the start and end route nodes when their corresponding ready flags are non-zero.
// Combines the low bytes of both validation results with a bitwise AND while keeping the upper bytes of the first result.
extern "C" EU5_ABI unsigned int CreateRouteAStarEffect_ValidateEndpoints(CCreateRouteAStarEffect* effect) // GUESS: validates start and end route nodes
{
    constexpr unsigned int kStartLabelLength = 5u;
    constexpr unsigned int kEndLabelLength = 3u;

    RouteLabel startLabel;
    RouteLabel endLabel;
    unsigned int firstResult = 0u;
    unsigned int secondResult = 0u;

    if (effect->startReady != 0u)
    {
        startLabel.text = kStartEndpointLabel;
        startLabel.length = kStartLabelLength;
        startLabel.isEmpty = 0;
        firstResult = BindEffectParameter(&effect->startNode, effect, &startLabel);
    }

    if (effect->endReady != 0u)
    {
        endLabel.text = kEndEndpointLabel;
        endLabel.length = kEndLabelLength;
        endLabel.isEmpty = 0;
        secondResult = BindEffectParameter(&effect->endNode, effect, &endLabel);
    }

    unsigned int result = firstResult;
    unsigned char* resultBytes = reinterpret_cast<unsigned char*>(&result);
    resultBytes[0] &= static_cast<unsigned char>(secondResult);
    return result;
}
