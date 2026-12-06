#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* m, void* p);
struct MD { char b[0x40]; MD(void* p) { func_001FA490(this, p); } };
class UnkVirt_00957550 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void* v24();
};
struct S94CE10 { u8 p0[0x80]; s32 u80; u8 p1[0x8C - 0x84]; f32 u8C; };
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_00980610[];
extern "C" u8 D_00980620[];
extern "C" u8 D_00983290[];
extern "C" u8 D_009839E0[];
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" UnkVirt_00957550* func_00164070(void* a);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_009219E0(void* o, void* p);
extern "C" void func_00921CA0(void* o, s32 a);
extern "C" void func_009211F0(void* o, void* p);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" s32 func_002AF780(void* m, s32 a, MD* b, void* c, s32 d);
extern "C" void func_00932160(void* o, s32 a, s32 b, s32 c, s32 d, f32 f);
extern "C" void func_001FA0D0(MD* m, f32 a, f32 b, f32 c);
extern "C" void func_002F9510(void* p, void* o);
inline void* GetMgr() {
    if (D_00873234 == 0) {
        if (D_00874144 == 0) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009839E0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmThunderMaster_CStateSpawn_vfunc04_ENM_NIGH(S94CE10* self) {
    UnkVirt_00957550* s = func_00164070(self);
    char* b = (char*)s;
    self->u80 = 0;
    self->u8C = 1.5f;
    func_009219E0(s, D_00980610);
    func_00921CA0(s, 2);
    func_008D0250(b + 0xCD0, D_007C2DD0);
    *(s32*)(b + 0xD74) = 0;
    func_009211F0(s, D_00980620);
    *(s32*)(b + 0xDAC) = 1;
    MD m(b + 0xF30);
    func_001FA0D0(&m, 0.0f, 0.0f, 0.89f);
    *(s32*)(b + 0xFEC) = -1;
    *(s32*)(b + 0xFEC) = func_002AF780(GetMgr(), 0x40, &m, s, 0);
    s32 x = *(s32*)(b + 0x9DC);
    if (x == 0) {
        func_00932160(s, 0x28, 0, 1, 0, 1.0f);
        *(s32*)(b + 0xD74) = 1;
        self->u80 = 0;
    } else if (x == 1) {
        func_00932160(s, 0x29, 0, 1, 0, 1.0f);
        self->u80 = 10;
    } else if (x == 2) {
        func_00932160(s, 0x1B, 1, 0, 0, 0.2f);
        self->u80 = 20;
    }
    if (*(void**)(b + 0x9F0)) func_002F9510(*(void**)(b + 0x9F0), s);
}
