#include "common.h"
extern "C" {
extern void* D_00873264; extern s8 D_00872C2C; extern u8 D_00874A00[]; extern u8 D_008977C0[];
extern u8 D_00872038;
void func_002C2510(void* p); void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_0067ECC8(void* p, s32 c, u32 n);
s32 func_000FD610(void* p);
s32 func_000FD720(void* p);
void func_000FD460(void* p, s32 a, s32 b, s32 c, s32 d);
void* func_000FDA10(void* p, s32 a);
void func_000FD190(void* p);
void func_00505020(void* p, s32 a);
void func_002C4C60(void* p, s32 a, s32 b);
}
struct Mgr { char p0[4]; void* m4; char p1[4]; void* mC; };
inline Mgr* GetMgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008977C0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return (Mgr*)D_00873264;
}
struct PT { u16 lc; };
struct T { char p0[0x2C]; char m2C[0x44]; PT pt; };
struct Self { char p0[4]; char m4[0x14]; T* m18; };
extern "C" void func_00423070(Self* s);
extern "C" void func_004239C0(Self* s);
inline bool RdyA(Self* s) {
    if (func_000FD610(s->m18->m2C) && func_000FD720(s->m18->m2C)) return true;
    return false;
}
inline bool RdyB(Self* s) {
    if (func_000FD610(s->m18) && func_000FD720(s->m18)) return true;
    return false;
}
#define PT_YIELD(pt, L) do { flag = 0; (pt)->lc = L; case L: if (flag == 0) return 1; } while (0)
extern "C" s32 func_00424480(Self* self) {
    char flag = 1;
    PT* pt = &self->m18->pt;
    switch (pt->lc) {
    case 0:
        func_0067ECC8(self->m4, 0, 0x14);
        while (!RdyA(self)) PT_YIELD(pt, 1720);
        func_00423070(self);
        func_000FD460(self->m18, 0x1273, 0xB, 0, 0);
        while (!RdyB(self)) PT_YIELD(pt, 1762);
        func_00505020(GetMgr()->mC, 3);
        {
            s32 id = *(s32*)((char*)func_000FDA10(self->m18, 0) + 0x14);
            func_002C4C60(GetMgr()->m4, 1, id);
        }
        if (D_00872038) func_000FD190(self->m18);
        for (;;) {
            func_004239C0(self);
            PT_YIELD(pt, 1777);
        }
    }
    flag = 0;
    pt->lc = 0;
    return 3;
}
