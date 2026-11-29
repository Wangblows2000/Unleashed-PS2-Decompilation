#include "common.h"
class N { public: virtual void v0(); virtual int* v1(); };
struct Node { char pad[0x18]; N* o; };
struct Str { char pad[12]; };
struct It { Node* n; };
struct T { char pad[0x68]; s32 f68; };
extern "C" char D_007EEEF0[];
extern "C" int D_007A6000[];
extern "C" int D_007B1EC8[];
extern "C" char D_007C2DD0[];
extern "C" void* func_00164070();
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_00176AD0(It*, void*, Str*);
extern "C" int func_00681890(int, int);
extern "C" int func_00391960(void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0016E2C0(void*, int);
extern "C" void func_00185C70(void*, f32);
extern "C" void func_001832D0(void*, void*);
extern "C" void func_00391760(T* t) {
    void* q = func_00164070();
    Str s; It it;
    int r2 = 0;
    func_000DCC90(&s, D_007EEEF0);
    func_00176AD0(&it, (char*)t + 0x38, &s);
    if (it.n != (Node*)((char*)t + 0x3C)) {
        N* o = it.n->o;
        int* r = o ? o->v1() : D_007A6000;
        if (!func_00681890(*r, D_007B1EC8[0])) r2 = func_00391960((char*)it.n + 0x18);
    }
    func_000D2760(&s, -1);
    switch (r2) {
    case 0:
        func_0016E2C0(q, 0xCA);
        t->f68 = 0;
        break;
    case 1:
    default:
        t->f68 = 2;
        break;
    }
    func_00185C70(q, -1.0f);
    func_001832D0(q, D_007C2DD0);
}
