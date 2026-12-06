#include "common.h"
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop(void);
extern "C" void func_000FD460(void*, s32, s32, s32, s32);
extern "C" s32 func_000FD610(void*);
extern "C" void func_004624B0(void*);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" char D_007FC350[];
inline void* operator new[](unsigned int, void* p) { return p; }
struct S00462790 { char pad[0x59]; u8 state; char pad5a[2]; char m5c[4]; };
extern "C" s32 func_00462790(S00462790* p) {
    s32 r = 0;
    HeapStack_Push(1);
    switch (p->state) {
    case 0: {
        char buf[0x100];
        new (buf) char[0x100]();
        func_00681230(buf, D_007FC350);
        func_000FD460(p->m5c, 0, 1, 0, 0);
        p->state++;
        break;
    }
    case 1:
        if (func_000FD610(p->m5c)) {
            func_004624B0(p);
            r = 1;
            p->state++;
        }
        break;
    default:
        func_004624B0(p);
        r = 1;
        break;
    }
    HeapStack_Pop();
    return r;
}
