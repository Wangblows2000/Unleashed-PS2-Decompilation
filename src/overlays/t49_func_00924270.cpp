#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct M_00924270 { f32 m[16]; };
struct Mgr1_00924270 { u8 on; u8 pad[3]; void* impl; };
class O_00924270 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
    u8 pad20[0xCC - 0x20];
    f32 fCC;
    u8 padD0[0x4D0 - 0xD0];
    M_00924270 m4D0;
    u8 pad510[0x594 - 0x510];
    void* p594;
    u8 pad598[0x9A8 - 0x598];
    s32 i9A8;
    u8 pad9AC[0x9E4 - 0x9AC];
    f32 f9E4;
    f32 f9E8;
    u8 pad9EC[0xAB0 - 0x9EC];
    s32 iAB0;
    s32 iAB4;
    u8 padAB8[0xCA0 - 0xAB8];
    CVector_ENM_DAY vCA0;
    u8 padCB0[0x10];
    CVector_ENM_DAY vCC0;
    CVector_ENM_DAY vCD0;
    u8 padCE0[0xD34 - 0xCE0];
    s32 iD34;
    s32 iD38;
    u8 padD3C[0x170C - 0xD3C];
    s32 i170C;
};
extern "C" Mgr1_00924270* D_00873264;
extern "C" s8 D_00873F94;
extern "C" u8 D_009481A0[];
extern "C" u8 D_00948A00[];
extern "C" u8 D_009449C0[];
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" void func_002C5000(void* m, s32 id, s32 a, s32 b);
extern "C" s32 func_00920220(O_00924270* self, s32 a);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" void func_0023AF90(O_00924270* self, s32 a, s32 b);
extern "C" void func_0039CCF0(void* p, void* name, M_00924270* m, s32 a);
extern "C" CVector_ENM_DAY func_001F9D00(const M_00924270* m);
extern "C" void func_00922DF0(O_00924270* self, s32 id);
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 f);
extern "C" f32 func_0039C0D0(void* p);
extern "C" void func_00926350(O_00924270* self, s32 s);
extern "C" void func_0091FE20(O_00924270* self, CVector_ENM_DAY v, f32 f);
inline Mgr1_00924270* GetMgr1_00924270() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948A00);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1_00924270*)D_009481A0;
    }
    return D_00873264;
}
extern "C" void func_00924270(O_00924270* self) {
    if (func_00920220(self, 1)) return;
    func_008CF260(&self->vCC0, self->vCD0);
    f32 k = 0.9f;
    self->vCC0.x *= k;
    self->vCC0.y *= k;
    if (self->iD38 && self->f9E8 > 0.0f) {
        f32 d = self->f9E4 / self->f9E8;
        self->vCC0.z += d;
        self->f9E4 -= d;
        self->f9E8 -= 1.0f;
        func_0023AF90(self, self->iAB4, 0);
        func_0023AF90(self, self->iAB0, 0);
    }
    if (self->i9A8 == 0) {
        M_00924270 m;
        func_0039CCF0(self->p594, D_009449C0, &m, 0);
        u8 b = func_001F9D00(&m).y < 1.0f;
        if (b) {
            s32 h = self->i170C;
            if (h < 0) {
                Mgr1_00924270* mg = GetMgr1_00924270();
                if (mg && mg->on && mg->impl) func_002C5000(mg->impl, h, -1, -1);
                self->i170C = -1;
            }
            func_00922DF0(self, 0x532AE);
            self->i9A8++;
        }
    } else if (self->v28()) {
        func_001F9D00(&self->m4D0);
        if (self->i9A8 == 1) {
            u8 a = self->iD34 == 0 ? 2 : 5;
            if (self->p594) {
                func_0039C9E0(self->p594, a, 0, 0, 0.5f);
                self->fCC = 1.0f;
            }
            self->fCC = func_0039C0D0(self->p594) / 60.0f;
        } else if (self->i9A8 == 2) {
            u8 a = self->iD34 == 0 ? 0 : 3;
            if (self->p594) {
                func_0039C9E0(self->p594, a, 0, 0, 0.5f);
                self->fCC = 1.0f;
            }
            func_00922DF0(self, 0x632AE);
        } else {
            func_00926350(self, 3);
        }
        self->i9A8++;
    }
    func_0091FE20(self, self->vCA0, 2.0f);
}
