#include "common.h"
struct Entry_00527A60 {
    s32 value;
    char* name;
};
struct Table_00527A60 {
    s32 mode;
    s32 count;
    Entry_00527A60* entries;
};
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" s32 func_00527A60(Table_00527A60* t, const char* key) {
    switch (t->mode) {
    case 0: {
        s32 i;
        for (i = 0; i < t->count; i++) {
            if (func_00681890(key, t->entries[i].name) == 0) {
                return t->entries[i].value;
            }
        }
        break;
    }
    case 1: {
        s32 lo = 0;
        s32 hi = t->count;
        while (hi - lo > 0) {
            s32 mid = (lo + hi) >> 1;
            s32 r = func_00681890(key, t->entries[mid].name);
            if (r == 0) {
                return t->entries[mid].value;
            }
            if (r > 0) {
                lo = mid;
            } else if (r < 0) {
                hi = mid;
            }
        }
        break;
    }
    }
    return -1;
}
