#include "RulerOrHeirIfRegentLink_Evaluate.h"

namespace {

bool EU5_ABI isValidObject(Validity* validity) {
    return validity->vtable->isValid(validity) != 0;
}

const char* EU5_ABI getNameText(const NameEntry* entry) {
    constexpr Byte kExternalStorageBit = 0x80;
    constexpr unsigned kStorageFlagOffset = 15;
    return (reinterpret_cast<const Byte*>(entry)[kStorageFlagOffset] & kExternalStorageBit)
        ? entry->external
        : entry->inlineText;
}

NameEntry* EU5_ABI lookupName(NameTable* table, int index) {
    constexpr unsigned kReaderIncrement = 2;
    constexpr unsigned kReadersBlocked = 1;
    while (__atomic_fetch_add(&table->lockState, kReaderIncrement, __ATOMIC_SEQ_CST) & kReadersBlocked) {
        __atomic_fetch_sub(&table->lockState, kReaderIncrement, __ATOMIC_SEQ_CST);
        while (__atomic_load_n(&table->lockState, __ATOMIC_RELAXED) & kReadersBlocked) {
            __builtin_ia32_pause();
        }
    }
    NameEntry* entry = index >= 0 && index < table->count ? table->entries[index] : nullptr;
    __atomic_fetch_sub(&table->lockState, kReaderIncrement, __ATOMIC_SEQ_CST);
    return entry ? entry : &gDefaultNameEntry;
}

void EU5_ABI reportInvalidCountry(CRulerOrHeirIfRegentLink* link, LinkContext* context, ScratchBuffer& scratch) {
    constexpr unsigned kMessageCapacity = 512;
    constexpr int kMaxMessageLength = 511;
    constexpr unsigned kDiagnosticSeverity = 1;

    NameTable* names = gNameTable;
    NameEntry* name = lookupName(names, link->nameIndex);
    if (!context->suppressed && !context->quiet) {
        scratch.message.length = 0;
        DiagnosticMessage& message = scratch.message;
        int size = FormatString(message.buffer, kMessageCapacity, kInvalidCountryFormat, getNameText(name));
        message.length = size < kMaxMessageLength ? size : kMaxMessageLength;
        StringView view{message.buffer, MeasureString(message.buffer), 0};
        ReportLinkError(&view, context->diagnostic, kDiagnosticSeverity);
    }
}

} // namespace

// Resolves a country and selects a character from its government, using a fallback government if the second check fails.
// If the first check fails, it reports a diagnostic unless suppressed and writes an empty scope.
extern "C" EU5_ABI ScopeValue* RulerOrHeirIfRegentLink_Evaluate(CRulerOrHeirIfRegentLink* link, ScopeValue* out, LinkContext* context) { // GUESS: evaluates the character link
    constexpr unsigned short kEmptyScope = 0;
    constexpr unsigned short kCountryScope = 8;
    constexpr unsigned short kCharacterScope = 11;
    constexpr Id kInvalidCountryId = ~Id{0};

    ScopeValue* current = context->current;
    unsigned short kind = kEmptyScope;
    Id characterId = 0;
    ScratchBuffer scratch;
    scratch.id = current->kind == kCountryScope ? static_cast<Id>(current->value) : kInvalidCountryId;
    Country* country = Country_ResolveById(&scratch.id);
    if (!isValidObject(&country->validity)) {
        reportInvalidCountry(link, context, scratch);
    } else {
        Government* government = isValidObject(&country->validity)
            ? &country->government
            : gFallbackGovernment;
        ChooseRulerOrHeirCharacter(government, &scratch.id);
        characterId = scratch.id;
        kind = kCharacterScope;
    }

    volatile ScopeValue* result = out;
    result->kind = kind;
    result->flags = 0;
    result->value = characterId;
    return out;
}
