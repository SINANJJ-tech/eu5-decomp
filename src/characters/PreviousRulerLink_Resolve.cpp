#include "PreviousRulerLink_Resolve.h"

inline bool checkValidity(ValidityInterface* validity) {
    return validity->vtable->isValid(validity) != 0u;
}

inline const char* getNameText(const NameEntry* entry) {
    constexpr unsigned char kExternalStorageBit = 0x80u;
    return (reinterpret_cast<const unsigned char*>(entry)[15] & kExternalStorageBit)
        ? entry->external
        : entry->text;
}

inline NameEntry* lookupNameEntry(NameTable* table, int index) {
    constexpr int kMemoryOrderSeqCst = 5;
    constexpr int kMemoryOrderRelaxed = 0;

    while (__atomic_fetch_add(&table->state, 2u, kMemoryOrderSeqCst) & 1u) {
        __atomic_fetch_sub(&table->state, 2u, kMemoryOrderSeqCst);
        while (__atomic_load_n(&table->state, kMemoryOrderRelaxed) & 1u) {
            __builtin_ia32_pause();
        }
    }
    NameEntry* entry = (index >= 0 && index < table->count) ? table->entries[index] : nullptr;
    __atomic_fetch_sub(&table->state, 2u, kMemoryOrderSeqCst);
    return entry ? entry : &gDefaultNameEntry;
}

inline void reportInvalidCountry(
    CPreviousRulerLink* link,
    LinkContext* context,
    LinkScratch& scratch
) {
    constexpr unsigned int kMessageCapacity = 512u;
    constexpr int kMaxFormattedLength = 511;
    constexpr unsigned int kErrorSeverity = 1u;

    NameTable* names = gNameTable;
    NameEntry* name = lookupNameEntry(names, link->nameIndex);
    if (!context->suppressed && !context->quiet) {
        scratch.message.length = 0;
        ErrorMessage& message = scratch.message;
        int size = FormatString(
            message.buffer,
            kMessageCapacity,
            kInvalidCountryFormat,
            getNameText(name)
        );
        message.length = size < kMaxFormattedLength ? size : kMaxFormattedLength;

        StringView view;
        view.text = message.buffer;
        view.length = MeasureString(message.buffer);
        view.flags = 0u;

        ReportLinkError(&view, context->diagnostic, kErrorSeverity);
    }
}

// Resolves the current scope as a country and queries its government for the
// previous ruler character, falling back to the default government if a second
// validity check fails. If the country is invalid, formats and reports an error
// unless suppressed, then writes the resulting scope to out and returns out.
extern "C" EU5_ABI Scope* PreviousRulerLink_Resolve(
    CPreviousRulerLink* self,
    Scope* out,
    LinkContext* context
) {
    constexpr unsigned short kCountryScopeType = 8u;
    constexpr unsigned short kCharacterScopeType = 11u;
    constexpr unsigned int kInvalidCountryId = 0xFFFFFFFFu;

    Scope* current = context->current;
    unsigned short kind = 0u;
    unsigned int rulerId = 0u;

    LinkScratch scratch;
    scratch.key = (current->kind == kCountryScopeType)
        ? static_cast<unsigned int>(current->value)
        : kInvalidCountryId;
    Country* country = Country_ResolveById(&scratch.key);
    if (!checkValidity(&country->validity)) {
        reportInvalidCountry(self, context, scratch);
    } else {
        Government* government = checkValidity(&country->validity)
            ? &country->government
            : gFallbackGovernment;
        rulerId = GetPreviousRuler(government)->id;
        kind = kCharacterScopeType;
    }

    volatile Scope* result = out;
    result->kind = kind;
    result->flags = 0u;
    result->value = rulerId;
    return out;
}
