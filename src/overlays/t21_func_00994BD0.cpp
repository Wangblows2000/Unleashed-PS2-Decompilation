#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    u32 unk0[3];
    CVector_MORAY(const char* s) { func_001F9760(this, s); }
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
struct Mgr { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr* D_00873264;
extern s8 D_00874360;
extern u8 D_009A6500[];
extern u8 D_009A64F0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
}
inline Mgr* GetMgr() {
    if (!D_00873264) {
        if (!D_00874360) {
            func_002C2510(D_009A6500);
            func_00539F80(D_009A6500, (void*)func_002C2570, D_009A64F0);
            D_00874360 = 1;
        }
        D_00873264 = (Mgr*)D_009A6500;
    }
    return D_00873264;
}
struct O { u8 unk0[0x520]; char unk520[16]; };
extern "C" void func_002C5000(void*, s32, void*, s32);
extern "C" s32 func_002C5D30(void*, const CVector_MORAY&, f32, s32, s32);
extern "C" s32 func_00994BD0(O* s, void* a, s32 flag, s32 id) {
    if (flag) {
        if (id == -1) return -1;
        Mgr* m = GetMgr();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, a, -1);
        return -1;
    }
    return func_002C5D30(a, CVector_MORAY(s->unk520), 0.0f, 0, 0);
}
