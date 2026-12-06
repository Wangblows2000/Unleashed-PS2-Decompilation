// near miss: 50/59 words, collected from session-12 Phase 4 worker drafts
#include "common.h"
struct A_509E80 {
    char pad0[0xC];
    s32 uC;
    char pad10[4];
    void* u14;
    void* u18;
};
struct O_509E80 {
    char pad0[0xC];
    s32 uC;
    char pad10[4];
    void* u14;
    void* u18;
    s32 u1C;
    void** u20;
};
extern "C" void* Heap_Alloc(s32, s32, s32, s32);
extern "C" void* func_000D6BE0(unsigned int);
inline void* operator new[](unsigned int n) { return func_000D6BE0(n); }
extern "C" void func_00509A40(O_509E80*, void*);
extern "C" void func_00509B70(O_509E80*);
extern "C" void func_00509F70(O_509E80*, void*);
extern "C" void* func_00528290(void*);
extern "C" s32 func_00528370(void*);
extern "C" O_509E80* func_00509E80(O_509E80* o, A_509E80* a) {
    switch (a->uC) {
    case 0: {
        void* p = a->u14;
        func_00509B70(o);
        if (p) {
            func_00509F70(o, p);
            o->uC = 0;
            o->u1C = 1;
            o->u20 = new void*[1];
            *o->u20 = Heap_Alloc(func_00528370(o->u14), 0, 0, 0);
            o->u18 = func_00528290(o->u14);
        }
        break;
    }
    case 1:
        func_00509A40(o, a->u14);
        break;
    case 2: {
        void* p = a->u18;
        func_00509B70(o);
        o->uC = 2;
        o->u18 = p;
        break;
    }
    case 3:
        break;
    }
    return o;
}
