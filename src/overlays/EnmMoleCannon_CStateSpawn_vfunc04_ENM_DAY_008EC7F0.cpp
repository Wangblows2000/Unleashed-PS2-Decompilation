#include "common.h"
class UnkVirt_008EC7F0 {
public: char pad[0x1C];
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32 a, s32 b, s32 c, f32 f);
};
struct V3 { f32 v[3]; };
extern "C" UnkVirt_008EC7F0* func_00164070(void* s);
extern "C" V3 func_001F97A0(void* p);
extern "C" void func_002C5D30(s32 id, V3* v, s32 a, s32 b, f32 f);
extern "C" void* D_008713BC;
extern "C" u8* D_00872F48;
extern "C" void EnmMoleCannon_CStateSpawn_vfunc04_ENM_DAY(u8* self) {
    UnkVirt_008EC7F0* o = func_00164070(self);
    o->v26(4, 0, 0, 0.2f);
    *(s32*)(self + 0x5C) = 0;
    if (D_008713BC && *(s32*)(D_00872F48 + 0x34) == 0) {
        V3 t; t = func_001F97A0((u8*)o + 0x520);
        func_002C5D30(0x3AAE, &t, 0, 0, 0.0f);
    }
}
