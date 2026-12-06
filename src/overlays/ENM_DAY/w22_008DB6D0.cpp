/* w22: ENM_DAY 0x008DB6D0. Initialiser: a run of helper calls and virtual calls (vslots 37, 19, 38, 49; vptr +0x1C), points +0x594/+0x598 at +0x5A0 and copies f32 +0xAC8 to +0xA8C. Roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct W22Base { u8 unk0[0x1C]; };
struct W22S : W22Base {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19(s32 a, u32 b);
    virtual void unk_v20(); virtual void unk_v21(); virtual void unk_v22(); virtual void unk_v23();
    virtual void unk_v24(); virtual void unk_v25(); virtual void unk_v26(); virtual void unk_v27();
    virtual void unk_v28(); virtual void unk_v29(); virtual void unk_v30(); virtual void unk_v31();
    virtual void unk_v32(); virtual void unk_v33(); virtual void unk_v34(); virtual void unk_v35();
    virtual void unk_v36();
    virtual void unk_v37(void* a);
    virtual void unk_v38();
    virtual void unk_v39(); virtual void unk_v40(); virtual void unk_v41(); virtual void unk_v42();
    virtual void unk_v43(); virtual void unk_v44(); virtual void unk_v45(); virtual void unk_v46();
    virtual void unk_v47(); virtual void unk_v48();
    virtual void unk_v49();
    u8 unk20[0x4D0 - 0x20];
    u8 unk4D0[16];
    u8 unk4E0[0x594 - 0x4E0];
    void* unk594;
    void* unk598;
    u8 unk59C[0x9D4 - 0x59C];
    f32 unk9D4;
    u8 unk9D8[0xA8C - 0x9D8];
    f32 unkA8C;
    u8 unkA90[0xABC - 0xA90];
    f32 unkABC;
    u8 unkAC0[0xAC8 - 0xAC0];
    f32 unkAC8;
};
extern "C" u32 D_0087294C;
extern "C" void func_008CF460(void* self, s32 a, u32 b);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" void func_00278330(void* a, void* b, const CVector_ENM_DAY& c, void* d, f32 x, f32 y);
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" void func_008CF2F0(void* self, void* a);
extern "C" void func_008DB6D0(W22S* self) {
    func_008CF460(self, 9, D_0087294C);
    {
        CVector_ENM_DAY t = func_001F9D00(self->unk4D0);
        func_00278330(self, self, t, (u8*)self + 0x530, self->unk9D4, self->unkABC);
    }
    func_008CF2F0(self, func_001F7C90(1, 9));
    self->unk_v37(func_001F7C90(1, 8));
    self->unk594 = (u8*)self + 0x5A0;
    self->unk598 = (u8*)self + 0x5A0;
    func_001F9D00(self->unk4D0);
    self->unk_v19(2, 0x10003E8);
    self->unk_v38();
    self->unkA8C = self->unkAC8;
    self->unk_v49();
}
