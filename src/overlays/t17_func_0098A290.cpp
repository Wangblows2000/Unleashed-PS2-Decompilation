#include "common.h"
struct C_0086DC28;
extern "C" void func_001F9760(C_0086DC28*, const C_0086DC28*);
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    C_0086DC28(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0086DC28(const C_0086DC28& o) { func_001F9760(this, &o); }
    virtual ~C_0086DC28() {}
};
struct V4_0098A290 { f32 x; f32 y; f32 z; f32 w; V4_0098A290(const V4_0098A290& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct P_0098A290 { f32 x; f32 y; f32 z; f32 w; };
struct Q_0098A290 { u8 b[0x40]; };
class C_0086DB50 { public: s32 a; char pad[8]; C_0086DB50() : a(0) {} virtual ~C_0086DB50() {} };
class C_0086DAE0 : public C_0086DB50 { public: C_0086DC28 v; C_0086DAE0(const C_0086DC28& o) : v(o) {} virtual ~C_0086DAE0() {} };
class C_0086DAD0 : public C_0086DB50 { public: V4_0098A290 v; C_0086DAD0(const V4_0098A290& o) : v(o) {} virtual ~C_0086DAD0() {} };
class C_0086DAC0 : public C_0086DB50 { public: C_0086DAC0() {} virtual ~C_0086DAC0() {} };
class UnkVirt_0098A290 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(C_0086DB50*);
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(C_0086DB50*);
    virtual void v65(); virtual void v66();
    virtual void v67(C_0086DB50*);
};
extern "C" void* D_00872F48;
extern u8 D_007C2DE0[];
extern "C" UnkVirt_0098A290* func_001ED790(void*, s32, s32);
extern "C" void func_001FA490(Q_0098A290*, void*);
extern "C" void func_001F9F50(Q_0098A290*, s32);
extern "C" V4_0098A290 func_001F8B90(const Q_0098A290&);
extern "C" s32 func_0098A290(void* self, P_0098A290 p) {
    C_0086DAE0 m(C_0086DC28(p.x, p.y, p.z));
    func_001ED790(D_00872F48, 0, 0)->v64(&m);
    if (p.w >= 0.0f) {
        Q_0098A290 q;
        func_001FA490(&q, D_007C2DE0);
        func_001F9F50(&q, (s32)(182.04444885253906f * p.w));
        V4_0098A290 r = func_001F8B90(q);
        C_0086DAD0 m2(r);
        func_001ED790(D_00872F48, 0, 0)->v67(&m2);
    }
    C_0086DAC0 m3;
    func_001ED790(D_00872F48, 0, 0)->v45(&m3);
    return 1;
}
