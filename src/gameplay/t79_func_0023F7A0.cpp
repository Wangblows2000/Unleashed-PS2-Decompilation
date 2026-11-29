#include "common.h"
struct S { u8 active; char pad1[3]; void* m4; char pad2[0x40]; char name[4]; };
extern "C" s32 func_00119AD0(void* o);
extern "C" s32 func_0030A710(void** out, void* o, s32 i);
extern "C" s32 func_00681890(void* k, char* n);
extern "C" s32 func_00240DB0(void* m);
extern "C" void func_00116CB0(void* o, s32 v);
static inline s32 getA(S* s, void* key) {
    if (s->active) {
        if (key != 0) {
            if (func_00681890(key, s->name) != 0) return -1;
        }
        if (s->m4) return func_00240DB0(s->m4);
    }
    return -1;
}
static inline s32 getB(S* s) {
    if (s->active) {
        if (s->m4) return func_00240DB0(s->m4);
    }
    return -1;
}
extern "C" s32 func_0023F7A0(S* s, void* obj) {
    s32 t = func_00119AD0(obj);
    if (t == 2) {
        void* key;
        if (func_0030A710(&key, obj, 2) != 0) {
            func_00116CB0(obj, getA(s, key));
            return 1;
        }
    } else if (t == 1) {
        func_00116CB0(obj, getB(s));
        return 1;
    }
    return -1;
}
