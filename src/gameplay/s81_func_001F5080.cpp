#include "common.h"
extern "C" void* D_00872F70;
struct P { int a, b; };
extern "C" void func_0011AB60(void* p);
extern "C" void sq_pushobject(void* g, P p);
extern "C" void func_00116CB0(void* g, int x);
extern "C" int func_0011A500(void* g, int x);
extern "C" void func_0011A930(void* g, int x, P* o);
extern "C" void func_00116B70(void* g, void* p);
extern "C" void func_00116BB0(void* g, void* p);
extern "C" void func_00119B60(void* g, int x);
extern "C" u8 D_0084F410[];
class Bv { public: virtual void v0(); };
class SquirrelObject : public Bv {
public:
    int a; f32 b;
    SquirrelObject() { func_0011AB60(&a); }
    SquirrelObject(const SquirrelObject& o) : a(o.a), b(o.b) {}
    virtual ~SquirrelObject() { if (D_00872F70) func_00116BB0(D_00872F70, &a); }
};
struct In { int pad; P p; };
extern "C" int SquirrelObject_GetValueInt(SquirrelObject* out, In* in, int x) {
    SquirrelObject obj;
    sq_pushobject(D_00872F70, in->p);
    func_00116CB0(D_00872F70, x);
    bool ok = func_0011A500(D_00872F70, -2) >= 0;
    if (ok) {
        P t;
        func_0011A930(D_00872F70, -1, &t);
        func_00116B70(D_00872F70, &t);
        func_00116BB0(D_00872F70, &obj.a);
        obj.a = t.a;
        *(int*)&obj.b = t.b;
        func_00119B60(D_00872F70, 1);
    }
    func_00119B60(D_00872F70, 1);
    *(void**)out = D_0084F410;
    out->a = obj.a;
    out->b = obj.b;
    func_00116B70(D_00872F70, &out->a);
    return 0;
}
/* SquirrelObject_GetValueInt was func_001F5080 (address 0x001F5080); evidence: analysis/naming/names.csv */
