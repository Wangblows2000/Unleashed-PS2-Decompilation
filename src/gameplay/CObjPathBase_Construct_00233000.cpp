#include "common.h"
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
    SC& operator=(const SC& r) {
        SpCB* tmp = r.pi;
        if (tmp != pi) {
            if (tmp) tmp->add_ref();
            if (pi) pi->release();
            pi = tmp;
        }
        return *this;
    }
};
struct SP { void* px; SC pn; };
struct Str { u32 w; u32 n; char* p; const char* c_str() const { return (w & 1) ? p : (const char*)this + 1; } };
struct L { char b[8]; };
struct S {
    char pad0[0x1C]; void* vt1C;
    char pad20[0x48 - 0x20]; void* vt48;
    char pad4C[0x110 - 0x4C]; u8 b110;
    SP sp114; int i11C; SP sp120; int i128; int i12C; int i130; int i134; f32 f138;
};
extern "C" u8 D_00850B60[];
extern "C" u8 D_00850B90[];
extern "C" void CPathObject_Construct(S* self, void* a);
extern "C" void CPathDatabaseWrapper_Construct(L* l, void* a);
extern "C" void CPathDatabaseWrapper_Destruct(L* l, int f);
extern "C" SP func_00239350(L* l, const char* s);
extern "C" int func_002375B0(void* p, int a);
extern "C" SP func_00237630(void* p, int a);
extern "C" S* CObjPathBase_Construct(S* self, void* a1, void* a2, Str* name, int t0, int t1, int t2, f32 f) {
    CPathObject_Construct(self, a1);
    self->vt1C = D_00850B60;
    self->vt48 = D_00850B90;
    self->b110 = 0;
    self->sp114.px = 0;
    self->sp114.pn.pi = 0;
    self->sp120.px = 0;
    self->sp120.pn.pi = 0;
    self->i128 = 0;
    self->i12C = 0;
    self->i130 = t1;
    self->i134 = t2;
    self->f138 = f;
    L l;
    CPathDatabaseWrapper_Construct(&l, a2);
    self->sp114 = func_00239350(&l, name->c_str());
    self->i11C = func_002375B0(self->sp114.px, t0);
    self->sp120 = func_00237630(self->sp114.px, self->i11C);
    CPathDatabaseWrapper_Destruct(&l, -1);
    return self;
}
/* CObjPathBase_Construct was func_00233000 (address 0x00233000); evidence: analysis/naming/names.csv */
