#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_00952C00 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void* v24();
};
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_009800D0[];
extern "C" u8 D_009800E0[];
extern "C" UnkVirt_00952C00* func_00164070(void* a);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_009219E0(void* s, void* a);
extern "C" void func_00921CA0(void* s, s32 a);
extern "C" void func_009211F0(void* s, void* a);
extern "C" void func_00925AE0(void* s, s32 a, s32 b, s32 c, s32 d, f32 e);
extern "C" void func_003BFB50(void* p, s32 a);
extern "C" void func_001FA490(void* m, void* p);
extern "C" void func_002F9510(void* p, void* s);
extern "C" void EnmSpookyMaster_CStateSpawn_vfunc04_ENM_NIGH(char* self) {
    UnkVirt_00952C00* s = func_00164070(self);
    char* b = (char*)s;
    *(s32*)(self + 0x80) = 0;
    *(f32*)(self + 0x8C) = 1.5f;
    func_009219E0(s, D_009800D0);
    func_00921CA0(s, 0);
    func_008D0250(b + 0xCD0, D_007C2DD0);
    *(s32*)(b + 0xD74) = 0;
    func_009211F0(s, D_009800E0);
    *(s32*)(b + 0xDAC) = 1;
    s32 t = *(s32*)(b + 0x9DC);
    if (t == 0) {
        func_00925AE0(s, 0x28, 0, 1, 0, 1.0f);
        *(s32*)(b + 0xD74) = 1;
        *(s32*)(self + 0x80) = 0;
    } else if (t == 1) {
        func_00925AE0(s, 0x29, 0, 1, 0, 1.0f);
        if (*(s32*)(b + 0x9F8) == 0) {
            func_003BFB50(*(void**)(b + 0xFCC), 9);
        } else {
            func_003BFB50(*(void**)(b + 0xFCC), 10);
        }
        func_001FA490(b + 0x1070, s->v24());
        *(s32*)(b + 0x1064) = 1;
        *(s32*)(self + 0x80) = 10;
    } else if (t == 2) {
        func_00925AE0(s, 0x1B, 1, 0, 0, 0.2f);
        *(s32*)(self + 0x80) = 0x14;
    }
    if (*(void**)(b + 0x9F0) != 0) func_002F9510(*(void**)(b + 0x9F0), s);
}
