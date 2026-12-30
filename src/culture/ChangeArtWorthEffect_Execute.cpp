#include "ChangeArtWorthEffect_Execute.h"

// Looks up an artwork object from the tagged context data and checks its validity.
// If valid, adds the scaled worth delta to either the object's current worth or its base definition's scaled worth and clamps the result at zero; otherwise formats and reports an error.
extern "C" EU5_ABI void ChangeArtWorthEffect_Execute(CChangeArtWorthEffect* state, ChangeArtContext* ctx) // GUESS: executes artwork worth change effect
{
    ArtScratchBuffer buffer;
    TaggedArtData* tagged = ctx->tagged;
    int prefixValue;
    if (tagged->tag == kArtTag) {
        prefixValue = tagged->value;
    } else {
        prefixValue = kInvalidArtId;
    }
    buffer.prefix = prefixValue;

    ArtObject* obj = LookupArtObject(&buffer);
    bool valid = obj->vtable->isValid(obj);
    if (valid) {
        int worthDelta = EvaluateExpression(&state->unknown_40, ctx, ctx->unknown_28, &state->unknown_10);
        long long product = static_cast<long long>(worthDelta) * kWorthScale;
        long long base;
        if (obj->worth == 0) {
            ArtBaseDefinition* inner = static_cast<ArtBaseDefinition*>(obj->baseDefinition);
            base = static_cast<long long>(inner->baseWorth) * kWorthScale;
        } else {
            base = obj->worth;
        }
        long long total = base + product;
        long long clamped = (total > 0) ? total : 0;
        obj->worth = clamped;
    } else {
        buffer.status = 0;
        int written = FormatString(reinterpret_cast<char*>(&buffer), kArtErrorBufferSize, kInvalidScopeFormat, kScopeLabel);
        buffer.status = (written < kMaxArtErrorLength) ? written : kMaxArtErrorLength;
        ErrorCallbackPacket packet;
        packet.buffer = &buffer;
        int code = MeasureString(&buffer, kArtErrorBufferSize, kInvalidScopeFormat, kScopeLabel, &buffer);
        packet.code = code;
        packet.flag = 0;
        ReportEffectError(state, &packet);
    }
}
