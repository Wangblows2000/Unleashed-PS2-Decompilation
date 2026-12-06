#include "common.h"
struct CMessage_GAIA_1ST { s32 a; s32 b; s32 c; CMessage_GAIA_1ST() { a = 0; } virtual ~CMessage_GAIA_1ST() {} };
struct Message_MsgPlayCSD_GAIA_1ST : CMessage_GAIA_1ST { void* d; void* e; Message_MsgPlayCSD_GAIA_1ST(void* x, void* y) { d = x; e = y; } virtual ~Message_MsgPlayCSD_GAIA_1ST() {} };
struct E { u8 pad[0x34]; f32 g[4]; u8 rest[0x44 - 0x44]; };
struct A {
    u8 unk0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual s32 v29(); virtual void v30(); virtual void v31();
    virtual f32 v32();
    u8 p0[0xA98 - 0x20]; E* tbl; u8 p1[0xFF5 - 0xA9C]; u8 uFF5; u8 uFF6; u8 uFF7;
    u8 p3[0x1054 - 0xFF8]; s32 st; s32 u1058; s32 set; u8 p4[0x1068 - 0x1060]; s32 u1068;
};
struct P { u8 pad[0x60]; u32 t60; u32 t64; u32 t68; u32 t6C; u32 t70; u32 t74; u8 seq; u8 flip; u8 on; };
extern "C" void* D_00872F48;
extern "C" u8 D_0098EE18[];
extern "C" u8 D_0098EE28[];
extern "C" A* func_00164070(void* s);
extern "C" s32 func_00985170(A*);
extern "C" s32 func_00985240(A*);
extern "C" void func_00985830(A*, s32);
extern "C" void func_00985E30(A*, s32);
extern "C" void func_009853B0(A*, s32);
extern "C" void func_009854D0(A*, s32);
extern "C" void func_00985360(A*);
extern "C" void func_00985350(A*, s32);
extern "C" void func_0098A980(A*, s32);
extern "C" void func_0098AE60(P*);
extern "C" void* func_001ED970(void*);
extern "C" void func_003A2060(void*, void*);
extern "C" void BossDarkGaiaFirst_CStateAttack_vfunc05_GAIA_1ST(P* p) {
    A* u = func_00164070(p);
    f32 f = u->v32();
    if (p->t74) p->t74++;
    if (p->t60) {
        if (f >= (f32)p->t60) {
            s32 r = func_00985170(u);
            if (u->st == 2) {
                if (u->u1068 == 1) {
                    func_00985830(u, 0);
                } else if (u->u1068 == 2) {
                    Message_MsgPlayCSD_GAIA_1ST msg(D_0098EE18, D_0098EE28);
                    func_003A2060(func_001ED970(D_00872F48), &msg);
                }
            }
            if (u->u1068 == 2) p->t74 = 1;
            if (r) {
                if (u->u1068 == 1) func_00985E30(u, 0);
                p->t60 += r;
            } else {
                p->t60 = 0;
            }
        }
    }
    if (f >= (f32)p->t64) {
        s32 r;
        do {
            r = func_00985240(u);
            if (r < 0) p->t64 = -1;
            else p->t64 += r;
        } while (r == 0);
    }
    if (p->t68) {
        if (f >= (f32)p->t68) {
            if (u->st == 0) {
                func_009853B0(u, 0);
            } else if (u->st == 1) {
                func_009853B0(u, 1);
            } else if (u->st == 2) {
                func_009853B0(u, 0);
                func_009853B0(u, 1);
            }
            p->t68 = 0;
        }
    }
    if (p->t6C) {
        if (f >= (f32)p->t6C) {
            if (u->st == 0) {
                func_009854D0(u, 0);
            } else if (u->st == 1) {
                func_009854D0(u, 1);
            } else if (u->st == 2) {
                func_009854D0(u, 0);
                func_009854D0(u, 1);
            }
            p->t6C = 0;
        }
    }
    if (p->on) {
        if (f >= (f32)p->t70) {
            if (u->uFF5) {
                p->t70 = 0;
                p->on = 0;
                func_00985360(u);
            } else {
                p->t70 = (u32)((f32)*(volatile u32*)&p->t70 + u->tbl[u->set].g[u->st]);
                func_00985350(u, 0);
            }
        }
    }
    if (u->u1058 == 7) {
        if (f >= 85.0f) {
            if (u->uFF6) {
                func_0098A980(u, 0);
            } else {
                func_0098A980(u, 4);
                Message_MsgPlayCSD_GAIA_1ST msg(D_0098EE18, D_0098EE28);
                func_003A2060(func_001ED970(D_00872F48), &msg);
            }
        }
    }
    if (u->st == 2) {
        if (u->u1058 != 7 && f == 95.0f) func_00985E30(u, 3);
    }
    if (p->t74 > 10) {
        if (!u->uFF7 && !u->uFF6) func_0098AE60(p);
    }
    if (u->v29()) {
        if (u->uFF6 || u->uFF7) func_0098A980(u, 0);
        else func_0098AE60(p);
    }
}
