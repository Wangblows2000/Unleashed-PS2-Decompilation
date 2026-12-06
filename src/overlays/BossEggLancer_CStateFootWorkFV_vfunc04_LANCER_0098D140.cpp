#include "common.h"
struct P_0098D140 { u8 u0[0xB8]; f32 uB8; f32 uBC; f32 uC0; };
struct R_0098D140 { u8 u0[0x64]; f32 u64; f32 u68; f32 u6C; };
struct Str_0098D140 { u32 w0; u32 w4; char* p8; };
class UnkVirt_0098D140 {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual s32 v36(s32);
    u8 p20[0x994 - 0x20]; P_0098D140* u994; u8 p1[0x9D8 - 0x998]; R_0098D140* u9D8;
    u8 p2[0xA60 - 0x9DC]; u8 uA60[0xB40 - 0xA60]; u8 uB40[0xDEC - 0xB40]; s32 uDEC[0x40]; s32 uEEC[0xB0];
    s32 u11AC;
};
struct T_0098D140 { u8 u0[0x5C]; P_0098D140* u5C; };
extern "C" UnkVirt_0098D140* func_00164070(T_0098D140*);
extern "C" void func_00447B60(P_0098D140*);
extern "C" void func_00987A70(UnkVirt_0098D140*, s32);
extern "C" void func_0023B100(UnkVirt_0098D140*, s32, s32, s32);
extern "C" Str_0098D140* func_00164120(void*);
extern "C" void func_006819D8(void*, const char*);
inline const char* data_0098D140(Str_0098D140* s) { return (s->w0 & 1) ? s->p8 : (char*)s + 1; }
extern "C" void BossEggLancer_CStateFootWorkFV_vfunc04_LANCER(T_0098D140* t) {
    UnkVirt_0098D140* u = func_00164070(t);
    t->u5C = u->u994;
    if (!u->v36(0xC)) {
        u->v26(0xC, 1, 0, 0.2f);
    }
    func_00447B60(t->u5C);
    func_00987A70(u, 0);
    for (s32 i = 0; i < 3; i++) {
        func_0023B100(u, 0, u->uDEC[i], 0);
        func_0023B100(u, 0, u->uEEC[i], 0);
    }
    u->u11AC = 0;
    t->u5C->uB8 = u->u9D8->u64;
    t->u5C->uBC = u->u9D8->u68;
    t->u5C->uC0 = u->u9D8->u6C;
    func_006819D8(u->uB40, data_0098D140(func_00164120(u->uA60)));
}
