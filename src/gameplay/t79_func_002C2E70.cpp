#include "common.h"
struct W { u32 d[4]; };
struct O { char pad[0x10]; char name[0x10]; };
extern O D_00874A00;
extern W D_00885A50;
extern O* D_00873264;
extern s8 D_00872C2C;
extern "C" char D_007CE620[];
extern "C" void func_002C2510(O*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(O* m, void (*d)(), W* b);
extern "C" void func_006AC710(void* h, s32 v);
extern "C" void func_006AD750(void* h, s32 v);
extern "C" void func_00681230(char* buf, char* fmt, char* a, void* b);
extern "C" void func_006AE8C8(void* h, char* buf);
struct E { s32 m0; s32 m4; s32 m8; void* h; s32 m10; };
struct S { char pad[0xC]; E e[1]; };
extern "C" void func_002C2E70(S* s, s32 idx, void* arg) {
    char buf[0x100];
    void* h = s->e[idx].h;
    s32* p = &s->e[idx].m0;
    func_006AC710(h, *p);
    func_006AD750(h, 1);
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_00885A50);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    func_00681230(buf, D_007CE620, D_00873264->name, arg);
    func_006AE8C8(h, buf);
    s->e[idx].m4 = *p;
}
