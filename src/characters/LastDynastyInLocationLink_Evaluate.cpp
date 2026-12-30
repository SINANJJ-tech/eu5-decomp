#include "LastDynastyInLocationLink_Evaluate.h"

static const char* GetNameText(const NameEntry* name) {
    return (reinterpret_cast<const unsigned char*>(name)[15] & kExternalStringFlag)
        ? name->external
        : name->text;
}

static NameEntry* LookupName(NameTable* table, int index) {
    while (__atomic_fetch_add(&table->lockState, kReaderLockIncrement, kAtomicSeqCst) & kWriterLockBit) {
        __atomic_fetch_sub(&table->lockState, kReaderLockIncrement, kAtomicSeqCst);
        while (__atomic_load_n(&table->lockState, kAtomicRelaxed) & kWriterLockBit) {
            __builtin_ia32_pause();
        }
    }
    NameEntry* entry = index >= 0 && index < table->count ? table->entries[index] : nullptr;
    __atomic_fetch_sub(&table->lockState, kReaderLockIncrement, kAtomicSeqCst);
    return entry ? entry : &gDefaultNameEntry;
}

static Location* ResolveLocation(Scope* scope) {
    if (scope->kind == kLocationScopeKind && gLocationRegistryReady) {
        LocationRegistry* registry = gGameState;
        int index = static_cast<int>(scope->value);
        Location* place = index > 0 && index < registry->count
            ? registry->entries[index]
            : gDefaultLocation;
        if (place && place->vtable->isValid(place)) {
            return place;
        }
    }
    return gDefaultLocation;
}

// Clears the output scope and resolves the current scope to a location.
// If the location has a non-empty dynasty history, writes the last dynasty ID into the output scope.
// Otherwise looks up the link name and, if diagnostics are enabled, formats and reports an error.
extern "C" EU5_ABI Scope* LastDynastyInLocationLink_Evaluate(CLastDynastyInLocationLink* link, Scope* out, LinkContext* context) { // GUESS: evaluates link to last dynasty in location
    volatile Scope* result = out;
    result->header = 0;
    result->value = 0;
    Location* place = ResolveLocation(context->current);
    if (place->dynastyCount) {
        long long last = static_cast<long long>(place->dynastyCount) - 1;
        result->kind = kDynastyScopeKind;
        result->value = place->dynastyHistory[last];
        return out;
    }

    NameTable* names = gNameTable;
    NameEntry* name = LookupName(names, link->nameIndex);
    if (!context->suppressed && !context->quiet) {
        ErrorMessage message;
        message.length = 0;
        int size = FormatString(
            message.buffer,
            kErrorBufferCapacity,
            kInvalidFromScopeFormat,
            GetNameText(name));
        message.length = size < kMaxErrorMessageLength ? size : kMaxErrorMessageLength;
        StringView view{message.buffer, MeasureString(message.buffer), 0};
        ReportLinkError(&view, context->diagnostic, kReportSeverity);
    }
    return out;
}
