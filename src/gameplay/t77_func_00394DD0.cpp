#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct Mt { char b[0x40]; };
class C_0084A630 { public: s32 a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
struct C_00855F50 : public C_0084A630 { Mt* p; C_00855F50(Mt* q) : p(q) {} virtual ~C_00855F50() {} };
struct C_00850998 : public C_0084A630 { C_0084A2C0* p; C_00850998(C_0084A2C0* q) : p(q) {} virtual ~C_00850998() {} };
class UnkVirt_00394DD0 {
public:
    char pad[0x1C];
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
    virtual void v44(const struct C_00850998&);
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69(const struct C_00855F50&);
};
extern "C" void* D_00872F48;
extern "C" UnkVirt_00394DD0* func_001ED790(void*, s32, s32);
extern "C" void func_001FA490(void*, void*);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" void func_00394DD0(char* self) {
    UnkVirt_00394DD0* o = func_001ED790(D_00872F48, 0, 0);
    Mt m;
    C_0084A2C0 v;
    o->v69(C_00855F50(&m));
    o->v44(C_00850998(&v));
    func_001FA490(self + 0xC0, &m);
    func_000DB420(self + 0x200, v);
}
