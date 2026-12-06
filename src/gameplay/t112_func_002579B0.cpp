#include "common.h"
struct S8 { s32 x, y; };
class CD_SquirrelObject { public: s32 a; S8 b; CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); };
typedef CD_SquirrelObject P;
struct Z { s8 v; };
struct SgA { int a, b; };
struct M2579B0 { f32 m[12]; };
struct M4_2579B0 { f32 m[16]; };
struct O2579B0 { char pad[8]; void* n8; M2579B0 mC; char pad3C[4]; M4_2579B0 m40; char pad80[0x30]; };
struct Y2579B0 { char pad[0x14]; s32 n14; };
struct S2579B0 { char pad[0x34]; O2579B0* p34; };
extern "C" {
extern void* D_00872F70;
extern SgA D_00872D74;
extern s8 D_00872D70;
extern SgA* D_00873314;
extern char D_00880FF0[];
extern const char D_007C9EC8[];
void func_00307EC0(void*);
void func_00307F00();
void func_00307FF0(void*);
void func_00539F80(void*, void (*)(), void*);
P func_00307F60(SgA* g, s32 n);
void sq_pushobject(void* g, S8 b);
u32 sq_getstring_Wrapper(Z f, void* g, s32 n);
void func_00119B70(void* g);
P func_001F5340(const P& a, const char* k);
void func_006819D8(M2579B0* d, const M2579B0* s);
void func_00257530(S2579B0* s);
void* func_000D6BD0(u32 n);
void func_0067ECC8(void* p, s32 c, u32 n);
void func_001FA490(M4_2579B0* d, const M4_2579B0* s);
void func_00257E00(S2579B0* s, void* a, P* b, M2579B0* m, M4_2579B0* c, O2579B0* o);
void func_00258350(S2579B0* s, void* a, P* b, M2579B0* m, M4_2579B0* c, O2579B0* o);
void func_00258910(S2579B0* s, void* a, P* b, M2579B0* m, M4_2579B0* c, O2579B0* o);
void func_00258F90(S2579B0* s, void* a, P* b, M2579B0* m, M4_2579B0* c, O2579B0* o);
void func_00259420(S2579B0* s, void* a, P* b, M2579B0* m, M4_2579B0* c, O2579B0* o);
}
static inline u32 get_val(const P& t) {
    sq_pushobject(D_00872F70, t.b);
    u32 v = sq_getstring_Wrapper(Z(), D_00872F70, -1);
    func_00119B70(D_00872F70);
    return v;
}
inline SgA* inst() {
    if (!D_00873314) {
        if (!D_00872D70) {
            func_00307EC0(&D_00872D74);
            func_00539F80(&D_00872D74, func_00307F00, D_00880FF0);
            D_00872D70 = 1;
        }
        D_00873314 = &D_00872D74;
    }
    return D_00873314;
}
extern "C" void func_002579B0(S2579B0* self, void* a, Y2579B0* y, M4_2579B0* c, s32 mk) {
    SgA* g = inst();
    P s = func_00307F60(g, y->n14);
    M2579B0 m;
    func_006819D8(&m, (M2579B0*)get_val(func_001F5340(s, D_007C9EC8)));
    if (mk) {
        func_00257530(self);
        self->p34 = (O2579B0*)func_000D6BD0(0xB0);
        func_0067ECC8(self->p34, 0, 0xB0);
        self->p34->n8 = a;
        func_006819D8(&self->p34->mC, &m);
        func_001FA490(&self->p34->m40, c);
    }
    func_00257E00(self, a, &s, &m, c, self->p34);
    func_00258350(self, a, &s, &m, c, self->p34);
    func_00258910(self, a, &s, &m, c, self->p34);
    func_00258F90(self, a, &s, &m, c, self->p34);
    func_00259420(self, a, &s, &m, c, self->p34);
    func_00307FF0(g);
}
