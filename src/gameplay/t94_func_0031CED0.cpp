#include "common.h"
struct E31 { int a; int b; char pad2[0x1C - 0x8]; void* h; int f20; };
struct S31 { char pad[0xC]; E31 arr[1]; };
extern "C" s8 D_00872C2C;
extern "C" char* D_00873264;
extern "C" char D_00874A00[];
extern "C" char D_008867E0[];
extern "C" char D_007D36C8[];
extern "C" char D_007D36D0[];
extern "C" char D_007D36F0[];
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, int);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_006B2CD0(void*, int);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" int func_00681890(const char*, const char*);
extern "C" void func_006B3548(void*, int);
extern "C" void func_006B1CF8(void*, int, int);
extern "C" void func_006B1B40(void*, int);
extern "C" void func_006B1360(void*, char*, int);
extern "C" void func_0031CED0(S31* s, int idx, const char* name) {
    char buf[0x100];
    void* h = s->arr[idx].h;
    E31* e = &s->arr[idx];
    func_006B2CD0(h, e->a);
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008867E0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    func_00681230(buf, D_007D36C8, D_00873264 + 0x10, name);
    if (func_00681890(name, D_007D36D0) == 0 || func_00681890(name, D_007D36F0) == 0) {
        func_006B3548(h, 2);
        func_006B1CF8(h, 1, 1);
    } else {
        func_006B1CF8(h, 1, 1);
    }
    func_006B1B40(h, 1);
    func_006B1360(h, buf, 0);
    s->arr[idx].b = e->a;
}
