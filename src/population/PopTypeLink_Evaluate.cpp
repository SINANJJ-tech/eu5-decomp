#include "PopTypeLink_Evaluate.h"

namespace {

const char* getNameText(const NameEntry* entry) {
    return (reinterpret_cast<const unsigned char*>(entry)[15] & kSmallStringExternalFlag)
        ? entry->external
        : entry->text;
}

NameEntry* lookupNameEntry(NameTable* table, int index) {
    constexpr int kSeqCst = 5;
    constexpr int kRelaxed = 0;
    while (__atomic_fetch_add(&table->lockState, kReaderLockIncrement, kSeqCst) & kWriterLockMask) {
        __atomic_fetch_sub(&table->lockState, kReaderLockIncrement, kSeqCst);
        while (__atomic_load_n(&table->lockState, kRelaxed) & kWriterLockMask) {
            __builtin_ia32_pause();
        }
    }
    NameEntry* entry = index >= 0 && index < table->count ? table->entries[index] : nullptr;
    __atomic_fetch_sub(&table->lockState, kReaderLockIncrement, kSeqCst);
    return entry ? entry : &gDefaultNameEntry;
}

} // namespace

// Clears the output scope, resolves the current scope as a population, and writes its pop type ID if valid.
// When the population is invalid and diagnostics are enabled, formats and reports an error using the link's name.
extern "C" EU5_ABI Scope* PopTypeLink_Evaluate(CPopTypeLink* link, Scope* out, ScopeContext* context) { // GUESS: evaluates a pop type scope link
    volatile Scope* result = out;
    result->header = 0;
    result->value = 0;
    Scope* current = context->current;
    unsigned int key = current->kind == kPopulationScopeKind
        ? static_cast<unsigned int>(current->value)
        : kInvalidEntityId;
    Population* population = LookupPop(&key);
    if (population->vtable->isValid(population)) {
        result->kind = kPopTypeScopeKind;
        result->value = static_cast<unsigned long long>(static_cast<long long>(population->type->id));
        return out;
    }

    NameTable* names = gNameTable;
    NameEntry* name = lookupNameEntry(names, link->nameIndex);
    if (!context->suppressed && !context->quiet) {
        FormatBuffer message;
        message.length = 0;
        int size = FormatString(message.buffer, kMessageBufferCapacity, kInvalidFromScopeFormat, getNameText(name));
        message.length = size < kMessageMaxLength ? size : kMessageMaxLength;
        StringView view{message.buffer, MeasureString(message.buffer), 0};
        ReportLinkError(&view, context->diagnostic, kDiagnosticSeverity);
    }
    return out;
}
