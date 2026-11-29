#include "common.h"
struct X178 { char b[0x10]; };
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
extern "C" void func_00517E30(C_0084A2C0* v, const X178* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const X178& s) { func_00517E30(this, &s); }
    virtual ~C_0084A2C0() {}
};
class C_0084A630 {
public:
    s32 n0;
    char pad4[8];
    C_0084A630() : n0(0) {}
    virtual ~C_0084A630() {}
};
class C_0084EF38 : public C_0084A630 {
public:
    C_0084A2C0* p;
    char pad14[0xC];
    C_0084EF38(C_0084A2C0* v) : p(v) {}
    virtual ~C_0084EF38() {}
};
class UnkVirt_004C9000 {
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
    virtual void v63(C_0084A630* o);
};
struct Self { char pad[0x178]; X178 x178; };
extern "C" void* D_00872F48;
extern "C" s32 D_00872740;
extern "C" f32 D_00872750;
extern "C" const f32 D_007C3380[];
extern "C" C_0084A2C0 D_00898630;
extern "C" UnkVirt_004C9000* func_001ED790(void* g, s32 a, s32 b);
extern "C" void* func_0016B850(void* p);
extern "C" s32 func_00100740(void* p, s32 a);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" s32 func_004C9000(Self* self) {
    s32 id = *(volatile s32*)&D_00872740;
    if (func_00100740(func_0016B850(func_001ED790(D_00872F48, 0, 0)), id)) return 0;
    C_0084A2C0 v;
    C_0084EF38 o(&v);
    func_001ED790(D_00872F48, 0, 0)->v63(&o);
    C_0084A2C0 a = func_000ED2F0(v, D_00898630);
    f32 r0 = func_0067B4B8(a.x, a.z);
    func_000DB420(a, func_000ED2F0(C_0084A2C0(self->x178), D_00898630));
    f32 d = func_0067B4B8(a.x, a.z) - r0;
    if (d > D_007C3380[0]) {
        d = d - 2.0f * D_007C3380[0];
    } else if (d < -D_007C3380[0]) {
        d = d + 2.0f * D_007C3380[0];
    }
    if (d > 0.017453292f * D_00872750 || d < 0.017453292f * -D_00872750) return 1;
    return 0;
}
