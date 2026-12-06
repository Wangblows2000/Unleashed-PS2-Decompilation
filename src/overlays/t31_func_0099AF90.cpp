#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00874458;
extern u8 D_009A0070[];
extern u8 D_009A02F0[];
extern void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0300[];
extern void* D_00872F48;
extern char D_0099FA00[];
extern char D_0099FA18[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002AFC50(void* m, s32 id);
void* func_001ED970(void*);
}
static inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00874458) {
            func_002C2510(D_009A0070);
            func_00539F80(D_009A0070, (void*)func_002C2570, D_009A02F0);
            D_00874458 = 1;
        }
        D_00873264 = (Mgr1*)D_009A0070;
    }
    return D_00873264;
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            func_00539F80(D_009A02A0, (void*)func_002AF400, D_009A0300);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    return D_00873234;
}
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct Message_MsgPlayCSD_GAIA_2ND : CMessage_GAIA_2ND {
    const char* a;
    const char* b;
    Message_MsgPlayCSD_GAIA_2ND(const char* x, const char* y) : a(x), b(y) {}
    virtual ~Message_MsgPlayCSD_GAIA_2ND() {}
};
extern "C" void func_003A2060(void*, CMessage_GAIA_2ND*);
struct Q { char pad[0x5A28]; int cnt; };
struct S {
    char p0[4]; u16 flags; char p6[0xE70 - 6]; Q* q; char pE74[0xEE8 - 0xE74];
    s32 h[2]; char pEF0[4]; s32 id; u8 f8; u8 f9;
};
extern "C" void func_0099AF90(S* s) {
    if (!s->f9 && s->f8) {
        Message_MsgPlayCSD_GAIA_2ND m(D_0099FA00, D_0099FA18);
        func_003A2060(func_001ED970(D_00872F48), &m);
        s->f8 = 0;
    }
    s32 id = s->id;
    if (id != -1) {
        Mgr1* m = GetMgr1();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, 0xA26AE, -1);
        s->id = -1;
    }
    for (u32 i = 0; i < 2; i++) {
        if (s->h[i] != -1) func_002AFC50(Mgr2(), s->h[i]);
    }
    s->flags |= 1;
    Q* q = s->q;
    if (q->cnt) q->cnt--;
}
