#include "common.h"
struct CVector_DRAGOON { f32 x, y, z; virtual ~CVector_DRAGOON() {} };
struct Idx { s32 v; };
struct CC_0098D1D0 {
    u64 w[2];
    CC_0098D1D0();
} __attribute__((aligned(16)));
struct CC_00998CF0 : public CC_0098D1D0 { CC_00998CF0(Idx n); };
struct CC_00998C10 : public CC_0098D1D0 { CC_00998C10(Idx a, Idx b); };
struct CO_00996120_009870C0 {
    char pad[8];
    CO_00996120_009870C0(const u32& m, const CVector_DRAGOON& p, const CVector_DRAGOON& z);
    ~CO_00996120_009870C0();
};
struct CO_00998BE0_00986C70 {
    char pad[8];
    CO_00998BE0_00986C70(const CO_00996120_009870C0& o);
    ~CO_00998BE0_00986C70();
};
struct Q { u8 p[0x168]; f32 u168; };
struct E { u8 p[0xCFC]; f32 uCFC; f32 uD00; f32 uD04; };
class UnkVirt_00998920 {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38();
    u8 p20[0x520 - 0x20]; CVector_DRAGOON u520; u8 p530[0xE74 - 0x530]; E* uE74; s32 uE78; f32 uE7C; f32 uE80; s32 uE84;
    f32 uE88; s32 uE8C;
};
typedef UnkVirt_00998920 S;
extern Idx D_008731D0;
extern Idx D_008731D4;
extern Idx D_008731D8;
extern Idx D_008731FC;
extern u32 D_008731B8;
extern "C" const CVector_DRAGOON D_007C2DD0;
extern "C" u8 D_0099C020[];
extern "C" const char* D_0099BEC0[];
extern "C" CVector_DRAGOON* func_009970A0(E*);
extern "C" f32 func_001F94F0(const CVector_DRAGOON&, const CVector_DRAGOON*);
extern "C" Q* func_00997080(E*);
extern "C" void* func_002A5FC0(const CC_0098D1D0&);
extern "C" u32 func_002A64D0(void*);
extern "C" u32 func_002A61B0(u32, const CC_0098D1D0&);
extern "C" void* func_00998BD0();
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void*, void*, s32, void*, const CO_00998BE0_00986C70&);
extern "C" void* func_00998BC0();
extern "C" s32 func_002C1BC0(void*);
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" s32 func_00998B90(E*, s32);
extern "C" s32 func_00998B80(E*, s32);
extern "C" void func_009899F0(E*, const char*);
extern "C" void func_00998920(S* s, f32 dt) {
    s->uE88 += dt;
    s->uE80 = s->uE80 + dt * (0.016666668f * s->uE74->uD00);
    s->uE7C = s->uE80 - s->uE74->uCFC;
    if (s->uE8C == 0) {
        CVector_DRAGOON* p = func_009970A0(s->uE74);
        f32 f = func_001F94F0(s->u520, p);
        if (s->uE7C < f && f < s->uE80 && s->u520.y < p->y &&
            p->y < 0.1f + (s->u520.y + func_00997080(s->uE74)->u168)) {
            u32 m = func_002A64D0(func_002A5FC0(CC_00998CF0(D_008731D0)));
            m = func_002A61B0(D_008731B8, CC_00998C10(D_008731D0, D_008731D4));
            m = func_002A61B0(m, CC_00998C10(D_008731D8, D_008731FC));
            InvokeTargetByIdWithFileLine((u8*)s + 0x20, D_0099C020, 0xAA, func_001ED750(func_00998BD0(), 0, 0),
                          CO_00998BE0_00986C70(CO_00996120_009870C0(m, *p, D_007C2DD0)));
            if (!func_002C1BC0(func_00998BC0())) {
                s32 k = func_00998B90(s->uE74, 2) ? 4 : 5;
                func_002C1A00(func_00998BC0(), 5, k);
            }
            if (func_00998B80(s->uE74, 2)) func_009899F0(s->uE74, D_0099BEC0[0]);
            s->uE8C = 1;
        }
    }
    if (s->uE74->uD04 <= s->uE88) s->v38();
}
