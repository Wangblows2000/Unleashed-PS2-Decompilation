#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct CMessage_BEETLE {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_BEETLE() { unk0 = 0; }
    virtual ~CMessage_BEETLE() {}
};
struct Message_MsgIsDead_BEETLE : CMessage_BEETLE {
    virtual ~Message_MsgIsDead_BEETLE() {}
};
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_0098AAD0 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13) V4(14)
    virtual void v60();
    virtual s32 v61(CMessage_BEETLE* q);
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) {}
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct B { u8 p0[0x90]; CVector_BEETLE u90; };
struct O { u8 p0[0x9DC]; u8 u9DC[0xD78 - 0x9DC]; f32 uD78; f32 uD7C; u8 p1[0xD94 - 0xD80]; s32 uD94; s32 uD98; };
struct T { u8 p0[0x5C]; O* u5C; B* u60; };
extern "C" void* D_00872F48;
extern "C" char D_00997968[];
extern "C" char D_00997978[];
extern "C" char D_00997990[];
extern "C" UnkVirt_0098AAD0* func_001ED790(void*, s32, s32);
extern "C" void func_00447FE0(B*, s32, s32, f32);
extern "C" void func_004475C0(B*, CVector_BEETLE*);
extern "C" s32 func_00447530(B*, s32, f32, f32);
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
extern "C" void BossEggBeetle_CStateFootWork2D_vfunc05_BEETLE(T* s) {
    UnkVirt_0098AAD0* v = func_001ED790(D_00872F48, 0, 0);
    if (v) {
        Message_MsgIsDead_BEETLE l;
        if (v->v61(&l)) {
            func_00447FE0(s->u60, 8, 0, 0.0f);
            return;
        }
    }
    CVector_BEETLE p(s->u60->u90);
    func_004475C0(s->u60, &p);
    if (!func_00447530(s->u60, 0, s->u5C->uD7C, s->u5C->uD78)) return;
    s->u5C->uD94--;
    if ((f32)s->u5C->uD94 <= 0.0f) {
        switch (s->u5C->uD98) {
        case 2: {
            {
                CO_0098D2F0_0098F3A0 c(D_00997968);
                SP r = func_001620C0(s->u5C->u9DC, c, 0.0f);
            }
            s->u5C->uD94 = 30;
            s->u5C->uD98 = 3;
            break;
        }
        case 3: {
            {
                CO_0098D2F0_0098F3A0 c(D_00997978);
                SP r = func_001620C0(s->u5C->u9DC, c, 0.0f);
            }
            s->u5C->uD94 = 1;
            s->u5C->uD98 = 4;
            break;
        }
        case 4: {
            {
                CO_0098D2F0_0098F3A0 c(D_00997990);
                SP r = func_001620C0(s->u5C->u9DC, c, 0.0f);
            }
            s->u5C->uD94 = 30;
            s->u5C->uD98 = 2;
            break;
        }
        }
    }
}
