#include "common.h"
struct P4Elem4F6750 {
    char pad0[0x34];
    void* unk34;
    char pad38[0x50 - 0x38];
};
struct P4Arr4F6750 {
    s32 count;
    P4Elem4F6750* items;
};
extern "C" void func_0051F1E0(void* a);
extern "C" s32 func_0051F120(P4Elem4F6750* e);
extern "C" s32 func_004F6750(void* self, P4Arr4F6750* arr) {
    P4Elem4F6750* e = arr->items;
    s32 r;
    for (s32 i = 0; i < arr->count; i++) {
        if (e->unk34 != 0) {
            func_0051F1E0(e->unk34);
            r = func_0051F120(e);
        }
        if (r < 0) {
            return r;
        }
        e++;
    }
    return 1;
}
