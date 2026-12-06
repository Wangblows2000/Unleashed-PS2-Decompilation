#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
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
struct Mtx { f32 m[16]; };
struct S {
    char pad0[0x1C]; void* vt1C;
    char pad20[0x48 - 0x20]; void* vt48;
    char pad4C[0x110 - 0x4C]; u8 b110;
    SP sp114; int i11C; SP sp120; int i128; int i12C; int i130; int i134; char pad138[8];
    Mtx m140; Mtx m180; f32 f1C0; f32 f1C4;
};
extern "C" u8 D_00850C80[];
extern "C" u8 D_00850CB0[];
extern "C" char D_007C6E30[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00880E10[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void* func_000E5540(void*, s32);
extern "C" void CPathObject_Construct(S* self, void* a);
extern "C" void CPathDatabaseWrapper_Construct(L* l, void* a);
extern "C" void CPathDatabaseWrapper_Destruct(L* l, int f);
extern "C" SP func_00239350(L* l, const char* s);
extern "C" int func_002375B0(void* p, int a);
extern "C" SP func_00237630(void* p, int a);
extern "C" void func_001FA490(Mtx*, const Mtx&);
extern "C" Mtx func_001F9E20(const Mtx*);
static inline void* getInst() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00880E10);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" S* CObjHangPath_Construct(S* self, void* a1, Str* name, int t0, int t1, const Mtx* m, f32 f) {
    CPathObject_Construct(self, func_000E5540(getInst(), 11));
    self->vt1C = D_00850C80;
    self->vt48 = D_00850CB0;
    self->b110 = 0;
    self->sp114.px = 0;
    self->sp114.pn.pi = 0;
    self->sp120.px = 0;
    self->sp120.pn.pi = 0;
    self->i128 = 0;
    self->i12C = 0;
    self->i130 = t1;
    func_001FA490(&self->m140, *m);
    self->f1C0 = f;
    L l;
    CPathDatabaseWrapper_Construct(&l, a1);
    self->sp114 = func_00239350(&l, name->c_str());
    if (name->c_str() == D_007C6E30) self->i134 = 1; else self->i134 = 0;
    self->i11C = func_002375B0(self->sp114.px, t0);
    self->sp120 = func_00237630(self->sp114.px, self->i11C);
    func_001FA490(&self->m180, func_001F9E20(&self->m140));
    self->f1C4 = 1.0f;
    CPathDatabaseWrapper_Destruct(&l, -1);
    return self;
}
/* CObjHangPath_Construct was func_002340A0 (address 0x002340A0); evidence: analysis/naming/names.csv */
