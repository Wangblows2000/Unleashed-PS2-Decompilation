#include "common.h"
struct W19B { u32 d[4]; };
struct Sg { u32 d0; void* p4; u32 pad[2]; };
extern Sg D_00874A00;
extern W19B D_00897DB0;
extern Sg* D_00873264;
extern s8 D_00872C2C;
extern "C" char D_007FC330[];
extern "C" void func_002C2510(Sg*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(Sg* m, void (*d)(), W19B* b);
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop();
extern "C" s32 func_00681230(char*, const char*, ...);
extern "C" void func_000FD460(void*, s32, s32, s32, s32);
extern "C" s32 func_000FD610(void*);
extern "C" void func_000FE1A0(void*, void*);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_000FD190(void*);
extern "C" void func_002C4C60(void*, s32, s32);
struct L {
    char b[0x30];
    L(void* p) { func_000FE1A0(this, p); }
    ~L() { func_000FD0C0(this, -1); }
    char* at(int i) { return (char*)func_000FDA10(this, i); }
};
struct S { char pad[0x59]; u8 b59; char pad5A[0x2E]; char m88[4]; };
inline Sg* get() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_00897DB0);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
extern "C" s32 func_00462610(S* s) {
    s32 r = 0;
    HeapStack_Push(0xB);
    switch (s->b59) {
    case 0: {
        char buf[0x100] = { 0 };
        func_00681230(buf, D_007FC330);
        func_000FD460(s->m88, 3, 0xB, 0, 0);
        s->b59++;
        break;
    }
    case 1:
        if (func_000FD610(s->m88)) {
            L l(func_000FDA10(s->m88, 0));
            void* m = get()->p4;
            func_002C4C60(m, 0, *(s32*)(l.at(0) + 0x14));
            func_000FD190(s->m88);
            s->b59++;
            r = 1;
        }
        break;
    default:
        r = 1;
        break;
    }
    HeapStack_Pop();
    return r;
}
