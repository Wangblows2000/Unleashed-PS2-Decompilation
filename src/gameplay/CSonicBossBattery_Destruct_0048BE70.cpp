#include "common.h"
class R { public: virtual ~R(); u16 h4; s16 cnt; };
class UnkVirt_0048BE70 { public: virtual void v0(); virtual void v1(); };
struct H { char pad[4]; u16 flags; };
struct VP { char pad[0xC]; void* vp; };
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_0085AB20[];
extern "C" u8 D_0085AB50[];
extern "C" char D_00898190[];
extern "C" s32 D_00873844;
extern "C" s8 D_00873840;
extern "C" void func_000DA190(void* p);
extern "C" void func_000FAF80(void* p);
extern "C" void DisplayerBase_Destruct(void* p, s32 f);
extern "C" void NNTexList_Destruct(void* p, s32 f);
extern "C" void NNOptMotionObject_Destruct(void* p, s32 f);
extern "C" void CGameObject3D_Destruct(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
struct S {
    char pad[0x1C]; void* vp1C; char pad2[0x48 - 0x20]; void* vp48; char pad3[0x5C - 0x4C]; H* h;
    UnkVirt_0048BE70 m60; char pad4[0x1B0 - 0x64]; char m1B0[0x18]; R* r; char m1CC[0x3F0 - 0x1CC];
    VP m3F0; char pad5[0x424 - 0x400]; u8 b424;
};
extern "C" S* CSonicBossBattery_Destruct(S* self, s16 flag) {
    if (self) {
        self->vp1C = D_0085AB20;
        self->vp48 = D_0085AB50;
        func_000DA190(self->m1B0);
        self->m60.v1();
        R* r = self->r;
        if (r) {
            if (r->h4 != 0) {
                if (--r->cnt == 0) delete r;
            }
            self->r = 0;
        }
        H* h = self->h;
        if (h) {
            h->flags |= 1;
            self->h = 0;
        }
        if (self->b424) {
            if (D_00873844 > 0) {
                if (--D_00873844 == 0) {
                    func_000FAF80(D_00898190);
                    D_00873840 = 0;
                }
                self->b424 = 0;
            }
        }
        if (&self->m3F0) self->m3F0.vp = D_0084A2C0;
        DisplayerBase_Destruct(self->m1CC, -1);
        NNTexList_Destruct(self->m1B0, -1);
        NNOptMotionObject_Destruct(&self->m60, -1);
        CGameObject3D_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* CSonicBossBattery_Destruct was func_0048BE70 (address 0x0048BE70); evidence: analysis/naming/names.csv */
