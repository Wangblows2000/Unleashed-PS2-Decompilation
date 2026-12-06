#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_00948A90[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
void func_001F9760(void* d, const void* s);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948A90);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1*)D_009481A0;
    }
    return D_00873264;
}
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct O929680 {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    u8 pad530[0x9E0 - 0x530];
    s32 unk9E0;
};
extern "C" s32 func_002C5D30(s32 id, const CVector_ENM_DAY& p, s32 a, s32 b, f32 f);
extern "C" void func_002C50D0(void* m, s32 id, const CVector_ENM_DAY& p);
extern "C" void func_00929680(O929680* self, s32 on) {
    if (on) {
        CVector_ENM_DAY v(self->unk520);
        s32 id = self->unk9E0;
        if (id == -1) {
            self->unk9E0 = func_002C5D30(0x31BAE, v, 0, 0, 0.0f);
        } else {
            Mgr1* m = GetMgr1();
            if (m && m->on && m->impl) func_002C50D0(m->impl, id, v);
        }
    } else {
        s32 id = self->unk9E0;
        if (id != -1) {
            Mgr1* m = GetMgr1();
            if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
            self->unk9E0 = -1;
        }
    }
}
