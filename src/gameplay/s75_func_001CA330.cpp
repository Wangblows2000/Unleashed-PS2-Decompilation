#include "common.h"
struct O170 { char pad[0x170]; void* p170; };
extern "C" void* func_0016B850(void*);
extern "C" s32 func_00100740(void*, s32);
extern "C" s32 func_001E25E0(void*);
extern "C" s32 func_001E24D0(void*);
extern "C" s32 func_00182E50(void*);
extern "C" void func_000DCC90(void*, s32);
extern "C" void func_0016B4F0(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_001DC4D0(void*);
extern "C" void func_001DC480(void*);
extern s32 D_00870FFC;
extern s32 D_00871000;
extern s32 D_00870FE0;
extern s32 D_00870FC4;
extern s32 D_00870FC8;
extern "C" void func_001CA330(O170* a) {
    void* s1;
    void* s0 = a->p170;
    s1 = func_0016B850(a);
    if (!func_00100740(s1, D_00870FFC) || !func_00100740(s1, D_00871000) || !func_00100740(s1, D_00870FE0) || func_001E25E0(s0) || func_001E24D0(s0)) {
        if (func_00182E50(s0)) {
            char t[16];
            func_000DCC90(t, D_00870FC4);
            func_0016B4F0(a, t);
            func_000D2760(t, -1);
        } else {
            char t[16];
            func_000DCC90(t, D_00870FC8);
            func_0016B4F0(a, t);
            func_000D2760(t, -1);
        }
    }
    if (func_001DC4D0(s0)) func_001DC480(s0);
}
