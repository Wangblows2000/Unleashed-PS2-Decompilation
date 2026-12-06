#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct N8DB070 { u8 pad0[0x14]; s32 unk14; };
class UnkVirt_008DB070_Sub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(s32 a);
};
class UnkVirt_008DB070 {
public:
    u8 pad0[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19(s32 a, u32 b);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37(void* n);
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    u8 pad20[0x4B0 - 0x20];
    u8 unk4B0[0x20];
    u8 unk4D0[0x530 - 0x4D0];
    u8 unk530[0x594 - 0x530];
    UnkVirt_008DB070_Sub* unk594;
    UnkVirt_008DB070_Sub* unk598;
    u8 pad59C[4];
    UnkVirt_008DB070_Sub unk5A0;
    u8 pad5A4[0x9D4 - 0x5A4];
    f32 unk9D4;
    u8 pad9D8[0x9F0 - 0x9D8];
    s32 unk9F0;
    u8 pad9F4[0xA8C - 0x9F4];
    f32 unkA8C;
    u8 padA90[0xABC - 0xA90];
    f32 unkABC;
    u8 padAC0[0xAC8 - 0xAC0];
    f32 unkAC8;
};
extern void* D_00872944;
extern "C" void func_008CF460(UnkVirt_008DB070* self, s32 a, void* b);
extern "C" CVector_ENM_DAY func_001F9D00(void* src);
extern "C" void func_00278330(f32 a, f32 b, UnkVirt_008DB070* self, UnkVirt_008DB070* o, const CVector_ENM_DAY& v, void* p);
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" void func_008CF2F0(UnkVirt_008DB070* self, void* n);
extern "C" void func_008DB070(UnkVirt_008DB070* self) {
    func_008CF460(self, 0xA, D_00872944);
    func_00278330(self->unk9D4, self->unkABC, self, self, func_001F9D00(self->unk4D0), self->unk530);
    func_008CF2F0(self, func_001F7C90(1, 0xA));
    self->v37(func_001F7C90(1, 8));
    self->unk594 = &self->unk5A0;
    self->unk598 = &self->unk5A0;
    func_001F9D00(self->unk4D0);
    self->v19(2, 0x10003E8);
    self->v38();
    self->unkA8C = self->unk9F0 == 0 ? self->unkAC8 : 0.0f;
    self->v49();
}
