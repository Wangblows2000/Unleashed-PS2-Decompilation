#include "common.h"
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC() : pi(0) {}
    ~SC() { if (pi) pi->release(); }
    void swap(SC& o) { SpCB* t = pi; pi = o.pi; o.pi = t; }
};
struct SP {
    void* px; SC pn;
    SP() : px(0) {}
    void swap(SP& o) { void* t = px; px = o.px; o.px = t; pn.swap(o.pn); }
    void reset() { SP().swap(*this); }
};
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; Q(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" {
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00881280[];
extern u8 D_00851C20[];
extern u8 D_00851C50[];
extern u8 D_0084A2C0[];
extern const C_0084A2C0 D_007C2DD0;
extern const Q D_007C2DC0;
extern const char D_007C2DE0[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_000E5540(void*, int);
void SetObjectCharacter_Construct(void*, s32);
void NNMotionObject_Construct(void*);
void NNTexList_Construct(void*);
C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
void func_001FA490(void*, const void*);
}
static inline void* Mgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00881280);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct S {
    char p0[0x1C]; void* vt1C; char p20[0x48 - 0x20]; void* vt48; char p4C[0xBC - 0x4C];
    s32 xBC, xC0, xC4, xC8; f32 xCC; SP spD0; SP spD8; s32 xE0, xE4, xE8, xEC;
    char oF0[0x230 - 0xF0]; char o230[0x370 - 0x230]; char o370[0x4B0 - 0x370]; char o4B0[0x4D0 - 0x4B0];
    char m4D0[0x40]; C_0084A2C0 v510; C_0084A2C0 v520; Q q530; s32 x540, x544, x548;
};
extern "C" S* Enemy_Construct(S* s) {
    SetObjectCharacter_Construct(s, func_000E5540(Mgr(), 7));
    s->vt1C = D_00851C20;
    s->vt48 = D_00851C50;
    s->xBC = 0;
    s->xC0 = 0;
    s->xC4 = 0;
    s->xC8 = 0;
    s->xCC = 1.0f;
    s->spD0.px = 0;
    s->spD0.pn.pi = 0;
    s->spD8.px = 0;
    s->spD8.pn.pi = 0;
    s->xE0 = -1;
    s->xE4 = 0;
    s->xE8 = 0;
    s->xEC = 0;
    NNMotionObject_Construct(s->oF0);
    NNMotionObject_Construct(s->o230);
    NNMotionObject_Construct(s->o370);
    NNTexList_Construct(s->o4B0);
    *(void**)((char*)&s->v510 + 0xC) = D_0084A2C0;
    func_001F94C0(&s->v510);
    *(void**)((char*)&s->v520 + 0xC) = D_0084A2C0;
    func_001F94C0(&s->v520);
    s->spD0.reset();
    s->spD8.reset();
    s->v510.x = 1.0f;
    s->v510.y = 1.0f;
    s->v510.z = 1.0f;
    func_000DB420(&s->v520, D_007C2DD0);
    s->q530 = D_007C2DC0;
    func_001FA490(s->m4D0, D_007C2DE0);
    s->x540 = 0;
    s->x544 = 0;
    s->x548 = 0;
    return s;
}
/* Enemy_Construct was func_002774F0 (address 0x002774F0); evidence: analysis/naming/names.csv */
