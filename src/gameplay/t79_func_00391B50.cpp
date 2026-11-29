#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M {
    char b[0x40];
    M(const M& o) { func_001FA490(this, &o); }
};
struct Q { f32 x, y, z, w; };
class UnkVirt_00391B50 {
public:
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
    virtual void v19();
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
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
};
struct G { char pad[0x40]; M m; };
extern "C" G* D_00872F48;
struct S { char pad[0x68]; u8 b68; };
extern "C" UnkVirt_00391B50* func_00164070();
extern "C" C_0084A2C0 func_001F9D00(const M& m);
extern "C" void func_0016DE50(UnkVirt_00391B50* o, const C_0084A2C0& q);
extern "C" C_0084A2C0 func_001F9C80(const M& m);
extern "C" void func_001859B0(UnkVirt_00391B50* o, const C_0084A2C0& v);
extern "C" Q func_001F8AC0(const C_0084A2C0& v, s32 n);
extern "C" void func_00184130(UnkVirt_00391B50* o, const Q& q);
extern "C" void func_00184160(UnkVirt_00391B50* o);
extern "C" void func_0016E2C0(UnkVirt_00391B50* o, s32 n);
extern "C" void func_001856E0(UnkVirt_00391B50* o, s32 n);
extern "C" void func_00391A00(S* s);
extern "C" void func_00391B50(S* s) {
    UnkVirt_00391B50* o = func_00164070();
    M m(D_00872F48->m);
    func_0016DE50(o, func_001F9D00(m));
    func_001859B0(o, func_001F9C80(m));
    func_00184130(o, func_001F8AC0(C_0084A2C0(0.0f, 1.0f, 0.0f), 0));
    func_00184160(o);
    func_0016E2C0(o, 0xCD);
    func_001856E0(o, 0x54);
    s->b68 = 0;
    o->v44();
    func_00391A00(s);
}
