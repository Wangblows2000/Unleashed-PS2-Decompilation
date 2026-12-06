#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class CO_000DCC90_000D2760 {
public:
    char pad[0x10];
    CO_000DCC90_000D2760(const void* s);
    ~CO_000DCC90_000D2760();
};
class UnkVirt_002E1640 {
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
    virtual void v35(class CO_000DCC90_000D2760* t);
};
struct S { char pad[0x18]; f32 f18; };
extern "C" u8 D_007CFF68[];
extern "C" UnkVirt_002E1640* func_00168CE0(S* s);
extern "C" C_0084A2C0 func_00189010(UnkVirt_002E1640* o);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 f);
extern "C" void func_00189070(UnkVirt_002E1640* o, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_00183250(UnkVirt_002E1640* o);
extern "C" void func_001856E0(UnkVirt_002E1640* o, s32 n);
extern "C" void CPlayerSpeedPosturePluginOnWater_vfunc01(S* s) {
    UnkVirt_002E1640* o = func_00168CE0(s);
    func_00189070(o, func_0016F6D0(func_00189010(o), s->f18));
    bool big = func_00183250(o).y > 10.0f;
    if (big) {
        CO_000DCC90_000D2760 t(D_007CFF68);
        o->v35(&t);
    }
    func_001856E0(o, 0x11);
}
/* CPlayerSpeedPosturePluginOnWater_vfunc01 was func_002E1640 (address 0x002E1640); evidence: analysis/naming/names.csv */
