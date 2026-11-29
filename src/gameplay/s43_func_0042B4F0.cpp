#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct P { f32 x, y, z, w; };
struct G { char pad[0x30]; f32 f; };
extern "C" G* D_00872F48;
extern "C" f32 D_008708D4;
extern "C" void func_001FA0A0(void*);
extern "C" void func_00517E30(void*, void*);
extern "C" void func_001FA0B0(void*, void*);
extern "C" void func_00516E40(void*, void*);
extern "C" void func_001F9E80(void*, void*);
extern "C" void func_001F9F90(void*, f32);
extern "C" void func_0042B4F0(char* t) {
    func_001FA0A0(t + 0xC0);
    { C_0084A2C0 a; func_00517E30(&a, t + 0x178); func_001FA0B0(t + 0xC0, &a); }
    { P b; func_00516E40(&b, t + 0x184); func_001F9E80(t + 0xC0, &b); }
    func_001F9F90(t + 0xC0, D_008708D4 * D_00872F48->f);
}
