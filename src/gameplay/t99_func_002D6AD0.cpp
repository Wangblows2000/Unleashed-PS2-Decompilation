#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
typedef CVector V;
extern "C" V func_000DB420(void*, const void*);
extern "C" V func_0025BDC0(void*, const void*);
struct CMessage {
    s32 a;
    char pad[8];
    CMessage() : a(0) {}
    virtual ~CMessage() {}
};
struct Message_MsgGetCameraTargetPosition : CMessage {
    V* p;
    Message_MsgGetCameraTargetPosition(V* q) : p(q) {}
    virtual ~Message_MsgGetCameraTargetPosition() {}
};
class UnkVirt_002D6AD0 {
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
    virtual void v43(Message_MsgGetCameraTargetPosition*);
};
struct Pl { char pad[0x14C]; V v14C; };
struct S2D { char pad[0x60]; V v60; V v70; };
extern char* D_00872F48;
extern f32 D_00871700;
extern "C" Pl* func_00164070();
extern "C" UnkVirt_002D6AD0* func_001ED790(void*, s32, s32);
extern "C" s32 func_001ED7D0(void*, s32, s32);
extern "C" f32 func_00164080(S2D*);
extern "C" f32 func_000F6AF0(S2D*);
extern "C" void func_000F6370(Pl*, V*, const V&, V*, f32);
extern "C" void func_002D6AD0(S2D* s) {
    UnkVirt_002D6AD0* cam;
    Pl* pl;
    pl = func_00164070();
    cam = func_001ED790(D_00872F48, 0, 0);
    V v;
    if (!func_001ED7D0(D_00872F48, 0, 0)) {
        Message_MsgGetCameraTargetPosition o(&v);
        if (cam) cam->v43(&o);
        func_000DB420(&v, o.p);
    } else {
        func_000DB420(&v, D_00872F48 + 0xD0);
    }
    func_0025BDC0(&s->v60, &pl->v14C);
    if (func_00164080(s) < D_00871700) func_000DB420(&s->v70, &v);
    func_000F6370(pl, &s->v60, V(0.0f, 1.0f, 0.0f), &s->v70, func_000F6AF0(s));
}
