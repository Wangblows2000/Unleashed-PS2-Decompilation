#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
void func_00168CE0(void*);
int func_00680488();
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); char pad[0x58]; };
class C_00852660 : public CC_00163E30 { public: C_00852660() {} virtual ~C_00852660() {} };
class C_00852520 : public C_00852660 { public: C_00852520() {} virtual ~C_00852520() {} };
class C_0084A720 { public: long use; long weak; C_0084A720() { use = 1; weak = 1; } virtual ~C_0084A720() {} };
class C_00852640 : public C_0084A720 { public: C_00852520* p; C_00852640(C_00852520* q) { p = q; } virtual ~C_00852640() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() { func_000D15C0(this); } };
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC() {}
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP {
    void* px; SC pn;
    SP(C_00852520* p) {
        px = p;
        pn.pi = 0;
        pn.pi = (SpCB*)new C_00852640(p);
        if (!pn.pi) {
            delete p;
            C_0084A6B0 e;
        }
        func_000E9D30(&pn, p, p);
    }
};
class V3C { public: virtual void v0(); virtual void v1(); virtual void v2(void* o); };
struct S { char pad0[0x14]; int i14; char pad18[0x20 - 0x18]; char v20[0x10]; f32 f30; int i34; f32 f38; V3C o3C; };
extern "C" char D_007C2DD0[];
extern "C" int D_008709F4;
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" SP func_00162200(void* o, f32 f, SP s);
extern "C" void CBoostCameraPlugin_vfunc00(S* self) {
    func_00168CE0(self);
    self->i14 = 0;
    func_000DB420(self->v20, D_007C2DD0);
    self->f30 = 9.587378008291125e-05f * (f32)D_008709F4;
    self->i34 = 0;
    self->f38 = 0.06f * (4.656613e-10f * (f32)func_00680488());
    self->o3C.v2(self);
    C_00852520* p = new C_00852520;
    SP s(p);
    func_00162200(&self->o3C, 0.0f, s);
}
/* CBoostCameraPlugin_vfunc00 was func_002A97A0 (address 0x002A97A0); evidence: analysis/naming/names.csv */
