#include "ResetRulerTitleEffect_Execute.h"

static void reportMissingScope(CResetRulerTitleEffect* effect, ExecutionScratch& scratch) {
    constexpr unsigned int kBufferCapacity = 512u;
    constexpr int kMaxMessageLength = 511;

    scratch.diagnostic.length = 0;
    DiagnosticBuffer& message = scratch.diagnostic;
    int size = FormatString(message.text, kBufferCapacity, kInvalidScopeFormat, kScopeLabel);
    message.length = size < kMaxMessageLength ? size : kMaxMessageLength;
    StringView view{message.text, MeasureString(message.text), 0};
    ReportEffectError(effect, &view);
}

// Resolves the character in the current scope and reports an error if it is invalid.
// Otherwise iterates over the character's realms, aborts if any realm is blocked,
// and clears the title of the first matching ruler entry in each realm.
extern "C" EU5_ABI void ResetRulerTitleEffect_Execute(
    CResetRulerTitleEffect* effect,
    EffectContext* context) {
    constexpr unsigned short kCharacterScopeKind = 11;
    constexpr ObjectId kInvalidObjectId = ~ObjectId{0};
    constexpr TaggedWord kRealmTagMask = 3;
    constexpr TaggedWord kSingleRealmTag = 1;
    constexpr TaggedWord kRealmListTag = 2;

    ExecutionScratch scratch;
    Scope& scope = *context->current;
    scratch.key = scope.kind == kCharacterScopeKind ? static_cast<ObjectId>(scope.payload) : kInvalidObjectId;
    Character* subject = Character_ResolveById(&scratch.key);
    if (!subject->vtable->isValid(subject)) {
        reportMissingScope(effect, scratch);
        return;
    }

    TaggedWord realms = subject->taggedRealms;
    const ObjectId* keys;
    int count;
    switch (realms & kRealmTagMask) {
        case kSingleRealmTag:
            keys = &scratch.key;
            scratch.key = static_cast<ObjectId>(realms >> 32);
            count = 1;
            break;
        case kRealmListTag: {
            const auto* list = reinterpret_cast<const RealmList*>(realms & ~kRealmTagMask);
            keys = reinterpret_cast<const ObjectId*>(list + 1);
            count = list->count;
            break;
        }
        default:
            return;
    }

    for (int i = 0; i < count; ++i) {
        scratch.key = keys[i];
        Realm* realm = ResolveRealm(&scratch.key);
        if (realm->isBlocked) {
            AbortOnBlockedRealm();
            return;
        }
        for (int j = 0; j < realm->rulerCount; ++j) {
            RulerEntry& ruler = realm->rulers[j];
            if (ruler.characterId == subject->id) {
                ruler.title.clear();
                break;
            }
        }
    }
}
