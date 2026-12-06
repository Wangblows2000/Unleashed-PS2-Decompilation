#include "common.h"
extern "C" void func_001F9760(void*, void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(void* s) { func_001F9760(this, s); } C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct F4 { f32 a, b, c, d; };
extern "C" char D_007C2DD0[];
extern "C" F4 D_007C2DC0;
extern "C" char D_007F5860[];
extern "C" char D_007F5818[];
extern f32 D_00871FBC;
extern void* D_00873270;
extern "C" char* func_003DCBA0(void*);
extern "C" int func_003DCB90(void*);
extern "C" int func_00681890(char*, void*);
extern "C" int func_003F4EF0(void*);
extern "C" int func_003F4F80(void*);
extern "C" int func_003F5010(void*);
extern "C" void func_003F51A0(void*);
extern "C" void func_003F55D0(void*);
extern "C" void func_003F5820(void*);
extern "C" void func_003F4620(void*, C_0084A2C0*);
extern "C" void func_003F4660(void*, C_0084A2C0*);
extern "C" void func_003F5880(void*);
extern "C" void func_003F58A0(void*, char*, int, f32);
extern "C" void func_004D5650(void*, int);
extern "C" void BasicString_AssignCStr(void*, char*);
extern "C" void func_00324900(int);
extern "C" void func_002C51C0(void*);
extern "C" void func_002C5C30(int, int, int, int);
extern "C" void func_003F4AB0(char* t, void* key) {
    char* s0 = func_003DCBA0(t + 0x5C);
    int s6 = func_003DCB90(t + 0x5C);
    if (!s0) return;
    int s2 = -1;
    int s1 = 0, s5;
    goto t1;
b1:
    if (func_00681890(s0 + s1 * 0xC0, key) == 0) { s2 = s1; goto done1; }
    s1++;
t1:
    if (s1 < s6) goto b1;
done1:
    if (s2 < 0) return;
    s5 = s2;
    s1 = s2;
    goto t2;
b2:
    if (func_00681890(s0 + s1 * 0xC0, key) == 0) s5 = s1;
    s1++;
t2:
    if (s1 < s6) goto b2;
    *(char**)(t + 0xAC) = s0;
    *(int*)(t + 0xB0) = s2;
    *(int*)(t + 0xB4) = s5;
    *(int*)(t + 0xA4) = func_003F4EF0(t);
    *(int*)(t + 0xA8) = func_003F4F80(t);
    *(int*)(t + 0xA0) = func_003F5010(t);
    func_003F51A0(t);
    func_003F55D0(t);
    func_003F5820(t);
    {
        C_0084A2C0 v90(D_007C2DD0);
        func_003F4620(*(void**)(t + 0x88), &v90);
    }
    {
        C_0084A2C0 v80(D_00871FBC, 0.0f, 0.0f);
        func_003F4660(*(void**)(t + 0x88), &v80);
    }
    {
        F4 q = D_007C2DC0;
        *(F4*)(*(char**)(t + 0x88) + 0x4F0) = q;
    }
    *(*(char**)(t + 0x88) + 0x4B9) = 0;
    func_003F5880(t);
    func_003F58A0(t, D_007F5860, 0, 0.0f);
    func_004D5650(*(void**)(t + 0x88), 1);
    *(u8*)(t + 0xF4) = 1;
    BasicString_AssignCStr(t + 0xF8, D_007F5818);
    if (*(int*)(t + 0xA4) == 0) {
        func_00324900(3);
        func_002C51C0(D_00873270);
    }
    *(u8*)(t + 0x9C) = 0;
    *(int*)(t + 0x94) = 1;
    func_002C5C30(0x2003A9, 0x10, 1, 0);
}
