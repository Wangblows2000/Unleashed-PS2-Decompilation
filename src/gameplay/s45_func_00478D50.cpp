#include "common.h"
extern "C" void func_00479E20(void* p);
extern "C" void func_0047A040(void* p);
extern "C" void func_0047A100(void* p);
extern "C" s32 EvCapTalkBgObi_CheckOpenMotion(void* p);
extern "C" void func_004799B0(void* p, int a);
struct T { char pad[0x184]; s32 st; };
extern "C" void func_00478D50(T* t) {
    switch (t->st) {
    case 0:
        func_00479E20(t);
        func_0047A040(t);
        func_0047A100(t);
        t->st = t->st + 1;
        break;
    case 1:
        if (EvCapTalkBgObi_CheckOpenMotion(t)) {
            func_004799B0(t, 2);
        }
        break;
    }
}
