#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct T60 { char b[0x10]; T60(int p); ~T60(); };
extern "C" void func_000DCC90(T60* t, int p);
extern "C" void func_000D2760(T60* t, int f);
inline T60::T60(int p) { func_000DCC90(this, p); }
inline T60::~T60() { func_000D2760(this, -1); }
class O { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(int a); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48();
};
struct S { char pad0[0x70]; f32 f70; u8 b74; };
extern "C" int D_00871B60;
extern "C" f32 D_008733C0;
extern "C" O* func_00164070(S* s);
extern "C" int func_00182E50(O* o);
extern "C" void func_0016E760(O* o, const T60& t);
extern "C" void func_001856D0(O* o, int n);
extern "C" void func_001DC470(O* o);
extern "C" void func_00185AB0(O* o, f32 f);
extern "C" CVector func_00183250(O* o);
extern "C" f32 func_001F93A0(const CVector& v);
extern "C" void* func_0018F280(O* o, int n);
extern "C" CVector func_00183720(O* o);
extern "C" int func_00167510(void* p, int* a, f32* b, int n);
extern "C" f32 func_00167660(int a);
extern "C" CVector func_001F93C0(const CVector& v);
extern "C" CVector func_0016F6D0(const CVector& v, f32 s);
extern "C" void func_00183320(O* o, const CVector& v);
extern "C" void func_0016E2C0(O* o, int n);
extern "C" void func_0016E370(O* o, f32 f);
extern "C" CVector func_0016E680(O* o);
extern "C" void func_001832D0(O* o, const CVector& v);
extern "C" void func_00176D50(S* s);
static inline f32 lim(void* p) {
    int a;
    f32 b;
    if (func_00167510(p, &a, &b, 0x6C)) return b * func_00167660(a);
    return D_008733C0;
}
extern "C" void CSonicStateBoostBlunder_vfunc06(S* self) {
    O* o = func_00164070(self);
    if (!func_00182E50(o)) {
        T60 t(D_00871B60);
        func_0016E760(o, t);
        return;
    }
    func_001856D0(o, 0x16);
    func_001DC470(o);
    func_00185AB0(o, -1.0f);
    if (func_001F93A0(func_00183250(o)) < 3.0f) self->b74 = 0;
    if (self->b74) {
        void* p = func_0018F280(o, 1);
        if (func_001F93A0(func_00183720(o)) > lim(p)) {
            CVector t = func_0016F6D0(func_001F93C0(func_00183720(o)), lim(p));
            func_00183320(o, t);
        }
        func_0016E2C0(o, 0x51);
        o->v48();
        self->f70 = 1.0f;
        func_0016E370(o, self->f70);
    } else {
        func_001832D0(o, func_0016F6D0(func_001F93C0(func_0016E680(o)), 1.0f));
        func_0016E2C0(o, 0x50);
        self->f70 = 1.0f;
        func_0016E370(o, self->f70);
    }
    o->v36(0x21);
    func_00176D50(self);
}
/* CSonicStateBoostBlunder_vfunc06 was func_00377650 (address 0x00377650); evidence: analysis/naming/names.csv */
