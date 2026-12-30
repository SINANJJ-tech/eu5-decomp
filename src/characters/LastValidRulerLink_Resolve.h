#pragma once
#include "../common/abi.h"

using Byte = unsigned char; // GUESS: 8-bit unsigned byte alias
using ObjectId = unsigned int; // GUESS: 32-bit object identifier alias

struct Scope { // GUESS: tagged script scope value
    unsigned short kind; // +0x00, GUESS: scope type identifier
    unsigned short flags; // +0x02, GUESS: scope flags
    unsigned int unknown_04; // +0x04
    unsigned long long value; // +0x08, GUESS: object ID stored in scope
};

struct LinkContext { // GUESS: evaluation context for scope links
    Scope* current; // +0x00, GUESS: current scope pointer
    Byte pad_08[24];
    Byte isQuiet; // +0x20, GUESS: non-zero suppresses error reporting
    Byte pad_21[15];
    Byte diagnostic[8]; // +0x30, GUESS: diagnostic target context
    Byte isSuppressed; // +0x38, GUESS: non-zero suppresses error reporting
};

struct CLastValidRulerLink {
    void* vtable; // +0x00, GUESS: virtual table pointer
    int nameIndex; // +0x08, GUESS: index into global link name table
};

struct ValiditySubobject; // GUESS: embedded validity interface inside Country

struct ValidityVTable { // GUESS: virtual table for ValiditySubobject
    void* unknown_00; // +0x00
    Byte (EU5_ABI *isValid)(ValiditySubobject* self); // +0x08, GUESS: returns non-zero if country is valid
};

struct ValiditySubobject { // GUESS: embedded validity interface inside Country
    ValidityVTable* vtable; // +0x00, GUESS: virtual table pointer
    bool check() { return vtable->isValid(this) != 0; }
};

struct Government { // GUESS: government sub-object of a country
    Byte unknown_00; // +0x00
};

struct Country { // GUESS: country game object
    Byte pad_00[8];
    ValiditySubobject validity; // +0x08, GUESS: validity check sub-object
    Byte pad_10[0x33D0];
    Government government; // +0x33E0, GUESS: country government sub-object
};

struct Character { // GUESS: character game object
    Byte pad_00[8];
    ObjectId id; // +0x08, GUESS: character identifier
};

struct NameEntry { // GUESS: small-string-optimized link name entry
    union {
        const char* external; // +0x00, GUESS: external string pointer
        char text[16]; // +0x00, GUESS: inline string buffer
    };

    const char* data() const {
        constexpr Byte kExternalStorageBit = 0x80u;
        return (reinterpret_cast<const Byte*>(this)[15] & kExternalStorageBit) ? external : text;
    }
};

extern "C" NameEntry gDefaultNameEntry; // GUESS: fallback name entry when lookup fails

struct NameTable { // GUESS: synchronized table of link name entries
    Byte pad_00[0x68];
    NameEntry** entries; // +0x68, GUESS: array of name entry pointers
    unsigned int unknown_70; // +0x70
    int count; // +0x74, GUESS: number of entries in table
    Byte pad_78[8];
    unsigned int lockState; // +0x80, GUESS: reader-writer lock state word

    NameEntry* lookup(int index) {
        constexpr int kSeqCst = 5;
        constexpr int kRelaxed = 0;
        constexpr unsigned int kWriterLockBit = 1u;
        constexpr unsigned int kReaderIncrement = 2u;

        while (__atomic_fetch_add(&lockState, kReaderIncrement, kSeqCst) & kWriterLockBit) {
            __atomic_fetch_sub(&lockState, kReaderIncrement, kSeqCst);
            while (__atomic_load_n(&lockState, kRelaxed) & kWriterLockBit) {
                __builtin_ia32_pause();
            }
        }
        NameEntry* entry = (index >= 0 && index < count) ? entries[index] : nullptr;
        __atomic_fetch_sub(&lockState, kReaderIncrement, kSeqCst);
        return entry ? entry : &gDefaultNameEntry;
    }
};

struct DiagnosticBuffer { // GUESS: formatted diagnostic message buffer
    char buffer[512]; // +0x000, GUESS: null-terminated text buffer
    int length; // +0x200, GUESS: clamped message length
};

struct StringView { // GUESS: pointer and length view of a string
    const char* text; // +0x00, GUESS: pointer to character data
    unsigned int length; // +0x08, GUESS: length in bytes
    Byte flags; // +0x0C, GUESS: view flags
};

extern "C" NameTable* gNameTable; // GUESS: global pointer to link name table
extern "C" Government* gFallbackGovernment; // GUESS: fallback government used on failed recheck
extern "C" const char kInvalidCountryFormat[]; // GUESS: format string for invalid country error
extern "C" EU5_ABI Country* Country_ResolveById(ObjectId* id); // GUESS: resolves country ID to Country
extern "C" EU5_ABI Character* GetLastRuler(Government* government); // GUESS: returns last ruler of a government
extern "C" EU5_ABI int FormatString(char* buffer, unsigned int capacity, const char* format, const char* arg); // GUESS: formats message into buffer
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: computes length of C string
extern "C" EU5_ABI void ReportLinkError(StringView* message, Byte* diagnostic, unsigned int severity); // GUESS: reports scope link diagnostic

extern "C" EU5_ABI Scope* LastValidRulerLink_Resolve( // GUESS: resolves country scope to its last valid ruler
    CLastValidRulerLink* link,
    Scope* out,
    LinkContext* context);
