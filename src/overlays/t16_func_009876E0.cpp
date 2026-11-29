#include "common.h"
struct CC_00322180 { u8 raw[0x50]; CC_00322180(); };
extern "C" void func_00322490(CC_00322180* p, s32 a);
extern "C" void* func_00987860(void* s);
extern "C" s32 func_00322280(void* p);
extern "C" f32 func_00322830(void* p);
extern "C" f32 func_003228E0(void* p, void* q, f32 a, f32 b);
extern "C" void func_00322870(void* p, f32 a);
struct T16O76E0 {
    u8 pad[0x520]; u8 u520[0xA18 - 0x520]; CC_00322180* ua18[15];
    f32 ua54; f32 ua58; f32 ua5c; u8 pad2[0xA6C - 0xA60]; s32 ua6c;
};
extern "C" void func_009876E0(T16O76E0* s, s32 k) {
    s32 tbl[4] = { 1, 2, 3, 4 };
    for (u32 i = 0; i < 4; i++) {
        CC_00322180* p = new CC_00322180();
        s->ua18[i] = p;
        if (p) func_00322490(p, tbl[i]);
    }
    s->ua6c = k;
    void* q = func_00987860(s);
    if (func_00322280(q)) {
        s->ua5c = func_00322830(q);
        s->ua54 = func_003228E0(q, s->u520, 100.0f, 1.0f);
        func_00322870(q, s->ua54);
        s->ua58 = s->ua5c;
    }
}
