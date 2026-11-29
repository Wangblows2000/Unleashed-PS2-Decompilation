#include "common.h"
extern "C" {
extern void* D_00873380;
void* func_004F73E0();
int func_004F7930(void* p);
void func_004FE090(void* s);
int* func_0034E190(void* p);
void* func_0034E1B0(void* p);
int* func_0034E1A0(void* p);
void* func_0034E240(void* p, int i);
int* func_0034E1E0(void* p, int i);
bool func_004F7690(void* a, void* b, int n, int v);
}
struct Ent { char pad[0x24]; u32 fl; };
struct Blk { char pad0[0x20]; Ent e[6]; char pad[0x14]; };
struct S { char pad[8]; int st; char pad1[0x18 - 0xC]; int idx; };
inline bool chk6() {
    if (!func_004F73E0()) return true;
    return func_004F7690(func_004F73E0(), func_0034E1B0(D_00873380), 0xC, *func_0034E1A0(D_00873380));
}
inline bool chk(int i) {
    if (i < 0 || i >= 6) return false;
    if (!func_004F73E0()) return true;
    return func_004F7690(func_004F73E0(), func_0034E240(D_00873380, i), 0x5488, *func_0034E1E0(D_00873380, i));
}
extern "C" void func_004FD930(S* s, int* p) {
    char* base = (char*)&((Blk*)s)[func_004F7930(func_004F73E0())] + 0x20;
    Ent* e = (Ent*)(base + s->idx * 0x28);
    e->fl |= 8;
    if (*p) {
        func_004FE090(s);
        return;
    }
    int fails = 0;
    int cur = *func_0034E190(D_00873380);
    int idx = s->idx;
    if (idx == 6) {
        if (!chk6()) fails++;
        if (cur != 0xC) fails++;
    } else {
        if (!chk(idx)) fails++;
    }
    if (fails) {
        e->fl |= 2;
        s->st = -0x3C;
        func_004FE090(s);
    } else {
        e->fl |= 4;
    }
}
