#include "common.h"
class ObjB { public: virtual void v0(); virtual void Destroy(); };
class Obj : public ObjB { public: s32 ref; };
struct Value {
    u32 type;
    union { s32 i; Obj* o; } p;
    Value() { type = 0x1000001; p.o = 0; }
    Value(s32 v) { type = 0x5000002; p.i = v; }
    ~Value() {
        if (type & 0x8000000) {
            if (--p.o->ref == 0) p.o->Destroy();
        }
    }
};
struct X { char pad[0xC]; Value vC; Value v14; };
struct Y { char pad[0xC]; struct Z { char pad[0x24]; X* p24; }* pC; };
struct Y0 { s32 p0; char pad[8]; Y::Z* pC; };
struct S { char pad[0x30]; s32 n30; char pad34[4]; Value v38; char pad40[0x10]; Value v50; char pad58[0x20]; Y0* p78; };
extern "C" void func_001576B0(S* s, const Value& v);
extern "C" s32 func_0013FC20(X* o, s32 k);
extern "C" void func_00157010(S* s, Value* v, s32 a, s32 b, Value* r, s32 c);
extern "C" void func_001575E0(S* s, s32 n);
extern "C" void func_00154F10(S* s, s32 a, s32 b) {
    Value v;
    X* o = s->p78->pC->p24;
    func_001576B0(s, s->v38);
    func_001576B0(s, Value(a));
    func_001576B0(s, o->vC);
    s32 k = (b != 0) ? b : func_0013FC20(o, s->p78->p0);
    func_001576B0(s, Value(k));
    func_001576B0(s, o->v14);
    func_00157010(s, &s->v50, 5, s->n30 - 5, &v, 0);
    func_001575E0(s, 5);
}
