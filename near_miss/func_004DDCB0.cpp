// near miss: 67/81, load order of 3 args before func_0039C850 (p60 last)
#include "common.h"
extern "C" void* func_000D6BD0(u32);
extern "C" void* NNObject_Construct(void*);
extern "C" void* NNOptMotionObject_Construct(void*);
extern "C" void func_00520C30(void*);
extern "C" void func_004DDE00(void*, void*);
extern "C" void func_0039C850(void*, s32, s32, s32);
extern "C" void func_0039C910(void*, s32, s32, s32);
extern "C" char* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, void*);
struct P4DDCB0 {
    char pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1C;
};
struct T4DDCB0 {
    char pad0[0x20];
    s32 f20;
    u8 b24;
    char pad25[3];
    s32 f28;
    u32 f2C;
    char pad30[0x5C - 0x30];
    void* p5C;
    void* p60;
    char pad64[0x90 - 0x64];
    char o90[0x20];
    char oB0[1];
};
extern "C" void func_004DDCB0(T4DDCB0* s, void* a, P4DDCB0* p) {
    s->f20 = 0;
    s->f28 = 0;
    s->b24 = 0;
    s->p5C = 0;
    func_00520C30(s->oB0);
    if (p->f18 > 0x10) {
        s->f2C |= 2;
        void* m = func_000D6BD0(0x150);
        if (m) m = NNOptMotionObject_Construct(m);
        s->p60 = m;
        s->p5C = m;
    } else {
        void* m = func_000D6BD0(0x1C);
        if (m) m = NNObject_Construct(m);
        s->p5C = m;
    }
    func_004DDE00(s, a);
    if (s->f2C & 2) {
        func_0039C850(s->p60, p->f1C, p->f14, 0);
        for (s32 i = 0; i < p->f1C; i++) {
            s32 b = *(s32*)(func_000FDA10(p, i) + 0x18);
            func_0039C910(s->p60, i, *(s32*)(func_000FDA10(p, i) + 0x14), b);
        }
    }
    func_000DA520(s->o90, s->p5C, a);
}
