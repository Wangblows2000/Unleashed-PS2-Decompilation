#include "common.h"
struct SndMgr { u8 on; u8 pad[3]; void* impl; };
struct PadSt { u32 m0; u32 m4; u32 m8; };
extern "C" {
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00897C70[];
extern SndMgr* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00897CA0[];
void func_000E1670(void* p);
void func_000E16E0(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
PadSt* func_000E19A0(void* p);
u32 func_000E1950(void* p, s32 a);
void func_00454B60(void* s);
void func_002C4FC0(void* m, s32 id, s32 a, s32 b, s32 c, s32 d);
void func_002C5C30(s32 id, s32 a, s32 b, s32 c);
}
static inline void* Pad() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline SndMgr* Snd() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CA0);
            D_00872C2C = 1;
        }
        D_00873264 = (SndMgr*)D_00874A00;
    }
    return D_00873264;
}
static inline s32 Get(s32* t, s32 i) { if (i < 0) return -1; if ((u32)i < 7) return t[i]; return -1; }
extern "C" void func_00454530(char* self) {
    s32 tab[7] = { 6, 2, 3, 2, 3, 3, 2 };
    s32 idx = *(s32*)(self + 0x174);
    s32 n = Get(tab, idx);
    if (n < 0) return;
    s32 cur = *(s32*)(self + 0x17C);
    u32 b = func_000E19A0(Pad())->m8;
    if (b & 0x10) {
        if (--cur < 0) cur = n - 1;
    } else if (b & 0x20) {
        if (++cur >= n) cur = 0;
    }
    if (cur != *(s32*)(self + 0x17C)) {
        *(s32*)(self + 0x17C) = cur;
        func_00454B60(self);
        if (func_000E1950(Pad(), 0) & 7) {
            SndMgr* m = Snd();
            if (m && m->on && m->impl) func_002C4FC0(m->impl, 0x904A9, 100, 0, 1, 1);
        } else {
            func_002C5C30(0x904A9, 0x10, 1, 0);
        }
    }
}
