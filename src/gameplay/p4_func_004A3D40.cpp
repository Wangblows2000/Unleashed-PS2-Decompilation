#include "common.h"
extern "C" {
void func_000D6BF0(void* p);
void func_000D6C10(void* p);
void func_000FD0C0(void* p, s32 f);
void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void* p, s32 f);
void func_00222E30(void* p, s32 f);
}
struct Flag004A3D40 {
    u8 pad[4];
    u16 h4;
};
struct Obj004A3D40b {
    u8 pad0[0x30];
    void* p30;
    u8 pad34[0x64 - 0x34];
    Flag004A3D40* p64;
    u8 pad68[0x9C - 0x68];
};
static inline void del004A3D40(void*& p) {
    if (p) {
        func_000D6C10(p);
        p = 0;
    }
}
extern "C" Obj004A3D40b* func_004A3D40(Obj004A3D40b* s, s16 flag) {
    if (s) {
        if (s->p30) {
            del004A3D40(s->p30);
        }
        s->p30 = 0;
        if (s->p64) {
            s->p64->h4 |= 1;
        }
        s->p64 = 0;
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct((u8*)s + 0x9C, -1);
        func_000FD0C0((u8*)s + 0x70, -1);
        func_000FD0C0((u8*)s + 0x38, -1);
        func_00222E30(s, -1);
        if (flag > 0) {
            func_000D6BF0(s);
        }
    }
    return s;
}
