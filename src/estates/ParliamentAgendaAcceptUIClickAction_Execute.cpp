#include "ParliamentAgendaAcceptUIClickAction_Execute.h"

// Validates that required action pointers are non-null, fetches the active actor token, and checks that the resolved actor object is valid; on failure, zeroes the output buffer and returns it.
// Otherwise reads the selected agenda entry from the provider's table, resolves it, resolves the country again, dispatches the acceptance action, and returns the output pointer.
extern "C" EU5_ABI unsigned long long ParliamentAgendaAcceptUIClickAction_Execute(CParliamentAgendaAcceptUIClickAction* action, ClickActionOutput* output) // GUESS: executes parliament agenda accept click action
{
    AgendaToken token;

    if (action->inner == nullptr || action->provider == nullptr || action->requiredPointer == nullptr) {
        ClickActionOutput zero = {};
        *output = zero;
        return reinterpret_cast<unsigned long long>(output);
    }

    void* global = gGameState;
    GlobalContext_GetHandle(global, &token, 1);

    CountryObject* country1 = Country_ResolveById(&token);

    ValidatableObject* object1 = &country1->object;
    void** vtable1 = object1->vtable;
    VirtualBoolFn isValid = reinterpret_cast<VirtualBoolFn>(vtable1[1]);
    if (isValid(object1) == 0) {
        ClickActionOutput zero = {};
        *output = zero;
        return reinterpret_cast<unsigned long long>(output);
    }

    AgendaContextData* inner = action->inner;
    AgendaProviderObject* provider = action->provider;
    void** vtable2 = provider->vtable;
    unsigned char* table = provider->table;
    VirtualIndexFn getIndex = reinterpret_cast<VirtualIndexFn>(vtable2[kProviderIndexVTableSlot]);
    int index = getIndex(provider);

    unsigned long long value = *reinterpret_cast<unsigned long long*>(
        table + kAgendaTableBaseOffset + static_cast<long long>(index) * 8);

    void* resolved = LookupResolutionObject(kAgendaEntryOffset + value);

    CountryObject* country2 = Country_ResolveById(&token);

    unsigned int code = inner->code;
    void* context = inner->context;
    unsigned long long extra = inner->extra;

    DispatchParliamentAgendaAccept(context, output, country2, resolved, extra, code);

    return reinterpret_cast<unsigned long long>(output);
}
