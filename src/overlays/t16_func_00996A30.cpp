#include "common.h"
extern "C" s32 func_0038A810();
extern "C" void func_00279210(void* s, s32 a);
extern "C" void* func_00987860(void* s);
extern "C" s32 func_00322280(void* p);
extern "C" f32 func_003228E0(void* p, void* q, f32 a, f32 b);
extern "C" void func_00322870(void* p, f32 a);
extern "C" void func_00988AF0(void* s);
extern "C" void func_00995B40(void* s, s32 a, s32 b, s32 c);
struct T16O6A30 { u8 pad[0x520]; u8 u520[0xA54 - 0x520]; f32 ua54; u8 pad2[0xCF8 - 0xA58]; s32 ucf8; };
extern "C" void func_00996A30(T16O6A30* s) {
    s32 f = 0;
    if (s->ucf8 == 0) {
        f = 1;
    } else if (func_0038A810()) {
        func_00279210(s, 0);
        f = 1;
    }
    if (f) {
        void* p = func_00987860(s);
        if (func_00322280(p)) {
            s->ua54 = func_003228E0(p, s->u520, 100.0f, 1.0f);
            func_00322870(p, s->ua54);
        }
        func_00988AF0(s);
        func_00995B40(s, 1, 4, 0);
    }
}
