#include "common.h"
extern "C" {
extern void* D_00870AF8;
extern char D_007C2DD0[];
void* func_00164070(void* o);
f32 func_00164080(void* o);
void func_001856E0(void* p, int a);
void func_001856D0(void* p, int a);
void func_0016E840(void* p, void* s);
void func_0016E5E0(void* p, f32 f, void* ob);
void func_000DCC90(void* ob, void* a);
void func_000D2760(void* ob, int f);
}
struct O { char pad[0x5C]; f32 f5C; };
extern "C" void func_0016F090(O* o) {
    void* s = func_00164070(o);
    if (func_00164080(o) > 0.5f) func_001856E0(s, 10);
    if (o->f5C >= 0.0f && func_00164080(o) > o->f5C) {
        char ob[16];
        func_000DCC90(ob, D_00870AF8);
        func_0016E5E0(s, 0.0f, ob);
        func_000D2760(ob, -1);
    } else {
        func_001856D0(s, 7);
        func_0016E840(s, D_007C2DD0);
    }
}
