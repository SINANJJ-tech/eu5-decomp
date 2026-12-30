#include "EstateConstructBuildingCommand_Execute.h"

// Looks up a location by index in the global game state, falling back to a default entry if the table is null or the index is zero or out of bounds.
// Resolves the country and selects either the country context or a global fallback context based on a virtual flag query.
// Processes and transforms the selected context data, then invokes the final building construction helper and returns its result.
extern "C" EU5_ABI unsigned long long EstateConstructBuildingCommand_Execute(
    CEstateConstructBuildingCommand* self,
    void* userData) // GUESS: resolves location and context, then executes construction
{
    Location** entrySlot;
    LocationTable* table = gGameState;
    if (table != nullptr) {
        unsigned short index = self->locationIndex;
        Location** entries = table->entries;
        int count = table->count;
        if (count <= static_cast<int>(index) || index == 0) {
            entrySlot = &gDefaultLocation;
        } else {
            entrySlot = entries + index;
        }
    } else {
        entrySlot = &gDefaultLocation;
    }

    void* finalParam = self->finalParam;
    Location* entry = *entrySlot;

    Country* country = Country_ResolveById(&self->countryRef);

    unsigned char flag = country->secondary.vtable->queryFlag(&country->secondary);

    CommandContext* ctx;
    if (flag == 0) {
        ctx = gFallbackGovernment;
    } else {
        ctx = &country->context;
    }
    void* ctxData = &ctx->data;

    void* processParam = self->processParam;
    void* result = ProcessCommandContext(ctxData, processParam);
    result = TransformCommandResult(result);

    return ExecuteBuildingConstruction_EstateConstructBuildingCommand(result, entry, finalParam, userData);
}
