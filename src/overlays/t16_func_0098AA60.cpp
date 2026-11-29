#include "common.h"
extern "C" void func_0098AFC0(void* s);
extern "C" s32 func_00322280(void* p);
extern "C" f32 func_003228E0(void* p, void* q, f32 a, f32 b);
extern "C" void func_00322870(void* p, f32 a);
extern "C" void func_00987FA0(void* s);
extern "C" void func_00987330(void* s, s32 a);
extern "C" void func_00988CE0(void* s);
extern "C" void func_00988B50(void* s);
extern "C" void func_00988C20(void* s);
struct T16OAA60 {
    u8 pad[0x520]; u8 u520[0xA18 - 0x520]; void* ua18[15];
    f32 ua54; f32 ua58; f32 ua5c; u8 pad2[0xA6C - 0xA60]; s32 ua6c;
    u8 pad3[0xBB0 - 0xA70]; s32 ubb0;
};
extern "C" void func_0098AA60(T16OAA60* s) {
    func_0098AFC0(s);
    if (s->ua58 == s->ua54) {
        void* p = s->ua18[s->ua6c];
        if (func_00322280(p)) {
            if (s->ua58 == 0.0f) {
                func_00322870(p, s->ua5c);
            } else {
                func_00322870(p, 0.0f);
            }
            s->ua54 = func_003228E0(p, s->u520, 100.0f, 1.0f);
            func_00322870(p, s->ua54);
        }
    }
    func_00987FA0(s);
    func_00987330(s, 0);
    if (s->ubb0 == 0) {
        func_00988CE0(s);
        func_00988B50(s);
    } else if (s->ubb0 == 1) {
        func_00988C20(s);
    }
}
