#include "common.h"
extern "C" void func_0047A170(void* p);
extern "C" s32 EvCapTalkBgObi_CheckCloseMotion(void* p);
extern "C" void func_00479E30(void* p);
extern "C" void func_0047A0C0(void* p);
extern "C" void func_0047AAB0(void* p);
extern "C" void func_004799B0(void* p, int a);
struct T { char pad[0x184]; s32 st; };
extern "C" void func_00479920(T* t) {
    switch (t->st) {
    case 0:
        func_0047A170(t);
        t->st = t->st + 1;
    case 1:
        if (EvCapTalkBgObi_CheckCloseMotion(t)) {
            func_00479E30(t);
            func_0047A0C0(t);
            func_0047AAB0(t);
            func_004799B0(t, 0);
        }
        break;
    }
}
