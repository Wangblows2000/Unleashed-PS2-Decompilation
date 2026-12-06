#include "common.h"

struct P8 { int a, b; };
struct SqObj;
extern "C" void SquirrelObject_Construct(SqObj*);
extern "C" void SquirrelObject_Destruct(SqObj*, int);
extern "C" void SquirrelObject_OperatorAssign(SqObj*, const SqObj*);
struct SqObj {
    int a;
    P8 o;
    SqObj() { SquirrelObject_Construct(this); }
    ~SqObj() { SquirrelObject_Destruct(this, -1); }
    SqObj& operator=(const SqObj& s) { SquirrelObject_OperatorAssign(this, &s); return *this; }
};
extern "C" void* D_00872F70;
extern "C" char D_007D2670[], D_007D2638[], D_007D2648[], D_007D2688[], D_007D2690[], D_007D26A0[];
extern "C" SqObj CameraControlParameter_SqRegisterClassType(void*, const char*, const char*);
extern "C" void sq_pushobject(void*, P8);
extern "C" SqObj CreateFunction(void (*)(), const char*, const char*);
extern "C" void func_00119B60(void*, int);
extern "C" void func_00305140();
extern "C" void func_003053C0();
extern "C" void func_00240000(SqObj*, void (*)(), int, const char*, int);
extern "C" void SqPlus_RegisterInstanceVariable_SFreeCameraParam(SqObj*, void (*)(), int, const char*, int);
extern "C" s32 func_0023FA00(s32, void*);

struct SFreeCameraParam { int x; };
struct CameraControlParameter {
    int a;
    SFreeCameraParam b;
};

// MW data-member pointers hold offset + 1; the cast below recovers the offset.
template <class V> struct CV { V CameraControlParameter::* var; };
struct ClassDef {
    void* v;
    const char* name;
    SqObj newClass;
    const char* base;
    ClassDef(const char* n, const char* bn = 0) : v(D_00872F70), name(n), base(bn) {
        newClass = CameraControlParameter_SqRegisterClassType(v, name, base);
        sq_pushobject(D_00872F70, newClass.o);
        CreateFunction(func_003053C0, D_007D2638, D_007D2648);
        func_00119B60(D_00872F70, 1);
    }
    ClassDef& var(int CameraControlParameter::* pv, const char* n) {
        CV<int> cv;
        cv.var = pv;
        func_00240000(&newClass, func_00305140, (int)*(char**)&cv - 1, n, 0);
        return *this;
    }
    ClassDef& var(SFreeCameraParam CameraControlParameter::* pv, const char* n) {
        CV<SFreeCameraParam> cv;
        cv.var = pv;
        SqPlus_RegisterInstanceVariable_SFreeCameraParam(&newClass, func_00305140, (int)*(char**)&cv - 1, n, 0);
        return *this;
    }
    ClassDef& en(s32 v, char* n) {
        func_0023FA00(v, n);
        return *this;
    }
};

extern "C" void CameraControlParameter_SqRegisterClass(void)
{
    ClassDef(D_007D2670)
        .var(&CameraControlParameter::a, D_007D2688)
        .var(&CameraControlParameter::b, D_007D2690)
        .en(0, D_007D26A0);
}
/* CameraControlParameter_SqRegisterClass was func_003051A0 (address 0x003051A0); evidence: analysis/naming/names.csv */
