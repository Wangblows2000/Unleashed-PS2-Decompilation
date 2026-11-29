#include "common.h"
extern "C" void func_001F94C0(void* v);
extern "C" void func_001F9760(void* v, const void* o);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class C_0084A630 {
public:
    s32 m0;
    char pad4[8];
    C_0084A630() : m0(0) {}
    virtual ~C_0084A630() {}
};
class C_0084EF38 : public C_0084A630 {
public:
    C_0084A2C0* p;
    C_0084EF38(C_0084A2C0* q) : p(q) {}
    virtual ~C_0084EF38() {}
};
class C_0084A650 : public C_0084A630 {
public:
    C_0084A2C0 v;
    C_0084A650(const C_0084A2C0& q) : v(q) {}
    virtual ~C_0084A650() {}
};
class UnkVirt_00488830 {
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
    virtual void v44();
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
    virtual void v63(C_0084A630* a);
    virtual void v64(C_0084A630* b);
};
extern "C" void* D_00872F48;
extern "C" UnkVirt_00488830* func_001ED790(void* p, s32 a, s32 b);
struct S { char pad0[0x2A4]; f32 a; char pad1[0x2B4 - 0x2A8]; f32 b; };
extern "C" void func_00488830(S* s) {
    C_0084A2C0 v;
    UnkVirt_00488830* o = func_001ED790(D_00872F48, 0, 0);
    if (o) {
        C_0084EF38 q(&v);
        o->v63(&q);
        v.y += s->a - s->b;
        C_0084A650 r(v);
        o->v64(&r);
    }
}
