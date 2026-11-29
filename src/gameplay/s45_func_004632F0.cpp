#include "common.h"
struct O { char pad[4]; unsigned char f : 1; };
struct T { char pad[0x50]; O* o; };
extern "C" s32 func_00216E60(void* p);
extern "C" void func_004629F0(void* p);
extern "C" void func_004629A0(void* p);
extern "C" void func_004632F0(T* t, s32 a) {
    if (func_00216E60((char*)t->o + 0x38)) {
        if (a) {
            func_004629F0(t);
        } else {
            func_004629A0(t);
        }
    }
    t->o->f = a;
}
