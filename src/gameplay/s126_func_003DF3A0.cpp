#include "common.h"
extern u8 D_0087357C;
struct H { char pad[4]; u16 fl; };
struct T { char p0[0xC]; int a0C; char p1[0x2DC - 0x10]; H* h2DC; H* h2E0; char p2[0x31C - 0x2E4]; H* h31C; char p3[0x34C - 0x320]; H* h34C; char p4[0x514 - 0x350]; int a514; };
extern "C" void func_003432D0(int);
extern "C" int func_00216E60(void*);
extern "C" void func_00216E70(void*);
extern "C" void func_00222E30(int, int);
extern "C" void func_00222FD0(int);
extern "C" void func_003DF3A0(char* t) {
    T* s = (T*)t;
    func_003432D0(*(int*)(t + 0x588));
    if (s->h2DC) { s->h2DC->fl |= 1; s->h2DC = 0; }
    if (s->h2E0) { s->h2E0->fl |= 1; s->h2E0 = 0; }
    if (s->h31C) { s->h31C->fl |= 1; s->h31C = 0; }
    if (s->h34C) { s->h34C->fl |= 1; s->h34C = 0; }
    if (func_00216E60(t + 0x474)) func_00216E70(t + 0x474);
    if (func_00216E60(t + 0x4B8)) func_00216E70(t + 0x4B8);
    if (func_00216E60(t + 0x4FC)) func_00216E70(t + 0x4FC);
    if (func_00216E60(t + 0x570)) func_00216E70(t + 0x570);
    if (D_0087357C) {
        if (func_00216E60(t + 0x2C0)) func_00216E70(t + 0x2C0);
    }
    if (func_00216E60(t + 0x3A8)) func_00216E70(t + 0x3A8);
    if (s->a514) { func_00222E30(s->a514, 1); s->a514 = 0; }
    func_00222FD0(s->a0C);
}
