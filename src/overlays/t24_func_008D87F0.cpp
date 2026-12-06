#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_00948460[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948460);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1*)D_009481A0;
    }
    return D_00873264;
}
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
class UnkVirt_008D87F0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 f);
    void func_008D7CE0();
    void func_008D8720();
    u8 pad20[0x520 - 0x20];
    u8 unk520[0xA04 - 0x520];
    s32 unkA04;
    u8 padA08[0xA70 - 0xA08];
    u8 unkA70[0xAF8 - 0xA70];
    s32 unkAF8;
    s32 unkAFC;
};
extern "C" char D_007C2DD0[];
extern "C" CVector_ENM_DAY func_008CF260(void* a, const char* b);
extern "C" s32 func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 f);
extern "C" void func_008D87F0(UnkVirt_008D87F0* self) {
    { CVector_ENM_DAY r = func_008CF260(self->unkA70, D_007C2DD0); }
    void (UnkVirt_008D87F0::*tbl[2])() = { &UnkVirt_008D87F0::func_008D7CE0, &UnkVirt_008D87F0::func_008D8720 };
    (self->*tbl[self->unkA04])();
    self->v26(1, 1, 0, 0.2f);
    self->unkAF8 = 1;
    s32 id = self->unkAFC;
    if (id >= 0) {
        Mgr1* m = GetMgr1();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, 0x12CAE, -1);
        self->unkAFC = -1;
    } else {
        self->unkAFC = func_002C5D30(0x12CAE, self->unk520, 0, 0, 500.0f);
    }
}
