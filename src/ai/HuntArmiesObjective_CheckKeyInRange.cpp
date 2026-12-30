#include "HuntArmiesObjective_CheckKeyInRange.h"

// Looks up an object from the global manager using the 16-bit index, falling back to the default object when out of bounds or null.
// Clamps the object's key to 0xFFFF and binary-searches the objective's ranges ordered by start + span.
// Returns 0 if the key is within the located range, or 2 otherwise.
extern "C" unsigned int EU5_ABI HuntArmiesObjective_CheckKeyInRange(CHuntArmiesObjective* self, const unsigned short* indexPtr) // GUESS: checks whether an indexed object's key falls inside any objective range
{
    constexpr unsigned int kInvalidKey = 0xFFFFu;
    constexpr unsigned int kResultMatched = 0u;
    constexpr unsigned int kResultNotMatched = 2u;

    LookupManager* manager = gGameState;
    LookupObject** slot;
    if (manager != nullptr) {
        unsigned int index = *indexPtr;
        slot = manager->objects + index;
        if (manager->objectLimit <= static_cast<int>(index) || index == 0) {
            slot = &gDefaultLocation;
        }
    } else {
        slot = &gDefaultLocation;
    }

    LookupObject* obj = *slot;
    int rawKey = obj->keyValue;
    unsigned int key = (static_cast<unsigned int>(rawKey) < kInvalidKey) ? static_cast<unsigned int>(rawKey) : kInvalidKey;

    int count = self->rangeCount;
    unsigned int result = kResultNotMatched;
    if (count != 0) {
        KeyRange* base = self->ranges;
        KeyRange* cur = base;
        KeyRange* end = base + count;
        if (count > 0) {
            long long len = count;
            while (len > 0) {
                long long mid = len >> 1;
                unsigned int sum = static_cast<unsigned int>(cur[mid].start) + static_cast<unsigned int>(cur[mid].span);
                if (sum >= key) {
                    len = mid;
                } else {
                    cur = cur + mid + 1;
                    len = len - mid - 1;
                }
            }
        }
        if (cur != end) {
            result = (key < static_cast<unsigned int>(cur->start)) ? kResultNotMatched : kResultMatched;
        }
    }
    return result;
}
