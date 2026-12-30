#include "DynastyLink_Evaluate.h"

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

void reportInvalidCharacter(CDynastyLink* link, ScopeContext* context) {
    NameTable* names = gNameTable;
    NameEntry* name = lookupNameEntry(names, link->nameIndex);
    if (!context->suppressed && !context->quiet) {
        FormatBuffer message;
        message.length = 0;
        int size = FormatString(message.buffer, kMessageBufferCapacity, kInvalidCharacterFormat, getNameText(name));
        message.length = size < kMessageMaxLength ? size : kMessageMaxLength;
        StringView view{message.buffer, MeasureString(message.buffer), 0};
        ReportLinkError(&view, context->diagnostic, kDiagnosticSeverity);
    }
}

} // namespace

// Resolves the current scope as a character and extracts its dynasty ID into the output scope.
// If the character is invalid, reports a diagnostic when enabled and writes a zeroed scope after callbacks return.
extern "C" EU5_ABI Scope* DynastyLink_Evaluate(CDynastyLink* link, Scope* out, ScopeContext* context) { // GUESS: evaluates a dynasty scope link
    Scope* current = context->current;
    unsigned int key = current->kind == kCharacterScopeKind
        ? static_cast<unsigned int>(current->value)
        : kInvalidEntityId;
    Character* character = Character_ResolveById2(&key);
    unsigned short kind = 0;
    unsigned int dynastyId = 0;
    if (character->vtable->isValid(character)) {
        kind = kDynastyScopeKind;
        dynastyId = character->dynastyId;
    } else {
        reportInvalidCharacter(link, context);
    }

    // The input scope can alias out, so commit only after all callbacks have returned.
    volatile Scope* result = out;
    result->kind = kind;
    result->flags = 0;
    result->value = dynastyId;
    return out;
}
