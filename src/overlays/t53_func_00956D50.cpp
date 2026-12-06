#include "common.h"
struct M40 { f32 m[16]; };
class UnkVirt_00956D50 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual M40* v24();
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009839C0[];
extern u8 D_00980118[];
extern u8 D_00980110[];
extern u8 D_00980108[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFA30(void* m, s32 id, M40* p);
void func_002AFC50(void* m, s32 id);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
u8* func_00164070(void* p);
f32* func_00164090(void* p);
u8* func_002EF2E0();
void func_001FA490(void* d, M40* s);
void func_00925AE0(void* o, s32 a, s32 b, s32 c, s32 d, f32 k);
void func_00925240(void* o, s32 a);
void func_00922D30(void* o, s32 a, s32 b, s32 c);
s32 func_00922910(void* o);
s32 func_00921960(void* o, void* p, f32 k);
s32 func_00922850(void* o, f32 k);
void func_00925050(void* o, void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839C0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmSpookyMaster_CStateSummon_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    UnkVirt_00956D50* v = (UnkVirt_00956D50*)o;
    s32 st = *(s32*)(self + 0x60);
    if (st == 0) {
        if (func_002AF860(GetMgr(), *(s32*)(self + 0x64))) {
            func_002AFA30(GetMgr(), *(s32*)(self + 0x64), v->v24());
        }
        *(f32*)(o + 0x1068) = *(f32*)(o + 0x1068) + 0.016666668f * *func_00164090(self);
        if (*(f32*)(o + 0x1068) > *(f32*)(func_002EF2E0() + 0x34)) {
            func_001FA490(o + 0x1070, v->v24());
            *(f32*)(o + 0x1068) = 0.0f;
            *(s32*)(o + 0x1064) = 1;
            func_00925AE0(o, 0x22, 0, 0, 0, 0.2f);
            func_002AFC50(GetMgr(), *(s32*)(self + 0x64));
            M40 m;
            func_001FA490(&m, v->v24());
            *(s32*)(self + 0x68) = func_002AF780(GetMgr(), 0x43, &m, 0, 1);
            func_00925240(o, 0);
            func_00922D30(o, 0x633AE, 0, -1);
            *(s32*)(self + 0x60) = 1;
        }
    } else if (st == 1) {
        if (func_00922910(o)) {
            if (!func_002AF860(GetMgr(), *(s32*)(self + 0x68))) {
                if (func_00921960(o, o + 0xCC0, *(f32*)(func_002EF2E0() + 0x18)) == 1) {
                    func_00925050(o, D_00980118);
                } else if (func_00922850(o, *(f32*)(o + 0x9EC))) {
                    func_00925050(o, D_00980110);
                } else {
                    func_00925050(o, D_00980108);
                }
            }
        }
    }
}
