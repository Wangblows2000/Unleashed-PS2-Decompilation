#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001FA3D0(void* d, f32 x, f32 y, f32 z);
struct Mtx { f32 m[16]; Mtx(const void* s) { func_001FA490(this, s); } };
struct MtxS { f32 m[16]; MtxS(f32 x, f32 y, f32 z) { func_001FA3D0(this, x, y, z); } };
struct Node { u8 pad[0x10]; f32 f10, f14, f18; };
struct Ref { Node* p; s32 n; };
class UnkVirt_008F2790 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    u8 pad20[0xA90 - 0x20];
    CVector_ENM_NIGH vA90;
    u8 padAA0[0xB20 - 0xAA0];
    u32 uB20;
    u8 padB24[0xC40 - 0xB24];
    void* pC40;
};
extern "C" void* D_00873234;
extern "C" s8 D_00874144;
extern "C" u8 D_00983290[];
extern "C" u8 D_009835C0[];
extern "C" void func_002AF400(void*);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_00539F80(void* obj, void (*dtor)(void*), void* rec);
extern "C" void func_002AF780(void* inst, s32 a, Mtx* m, s32 b, s32 c);
extern "C" Ref* func_00212E80(void* p);
extern "C" void func_00278870(UnkVirt_008F2790* s, f32 k);
extern "C" f32 func_001F96E0(CVector_ENM_NIGH* a, CVector_ENM_NIGH* b);
extern "C" CVector_ENM_NIGH func_008D29A0(const CVector_ENM_NIGH& a, f32 k);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
inline void* Inst() {
    if (D_00873234 == 0) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, func_002AF400, D_009835C0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" s32 func_008F2790(UnkVirt_008F2790* s, s32 flag) {
    if (func_00212E80(s->pC40)->n > 0) {
        if (flag) {
            if (s->uB20) {
                func_00278870(s, (f32)s->uB20);
                s->uB20 = 0;
            } else {
                func_00278870(s, 1.0f);
                s->uB20 = 0;
            }
        }
        Mtx m(s->v24());
        MtxS(2.0f, 2.0f, 2.0f);
        func_002AF780(Inst(), 3, &m, 0, 1);
        if (flag) {
            Node* p = func_00212E80(s->pC40)->p;
            CVector_ENM_NIGH v(p->f10, p->f14, p->f18);
            f32 d = func_001F96E0(&v, &s->vA90);
            if (d < 0.0f) {
                CVector_ENM_NIGH t = func_008D2A00(s->vA90, func_008D29A0(v, 1.2f * d));
                func_008D0250(&s->vA90, t);
            }
        }
        return 1;
    }
    return 0;
}
