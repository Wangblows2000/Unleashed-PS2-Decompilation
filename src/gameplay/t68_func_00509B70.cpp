#include "common.h"
extern "C" s32 func_00537180();
extern "C" void func_000D6700(void* p);
extern "C" void func_000D6C10(void* p);
struct Obj {
    char pad0[0x10];
    void* m10;
    s32 m14;
    s32 m18;
    s32 m1C;
    void** m20;
    s32 m24;
};
extern "C" void func_00509B70(Obj* o) {
    while (func_00537180()) {}
    for (int i = 0; i < o->m1C; i++) {
        if (o->m20[i]) {
            func_000D6700(o->m20[i]);
            o->m20[i] = 0;
        }
    }
    if (o->m20) {
        func_000D6C10(o->m20);
        o->m20 = 0;
    }
    o->m1C = 0;
    if (o->m10) {
        func_000D6700(o->m10);
        o->m10 = 0;
    }
    o->m14 = 0;
    o->m18 = 0;
    o->m24 = 0;
}
