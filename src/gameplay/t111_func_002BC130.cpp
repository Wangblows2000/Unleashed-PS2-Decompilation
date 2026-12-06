#include "common.h"
extern "C" {
void func_002194A0(void* d, void* s, void* a, s32 b, s32 n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
s32 func_00119AD0(void* L);
void sq_getstring(void* L, s32 i, void* out);
s32 sq_throwerror(void* L, char* m);
}
struct S16 { u32 w0; char c[4]; char* p; char* c_str() { return (w0 & 1) ? p : (char*)this + 1; } };
extern "C" void func_000DCC90(S16*, char*);
extern "C" void func_000D2760(S16*, s32);
extern "C" s32 func_00100740(S16*, char*);
struct Bs { Bs(void* s, void* a, s32 b, s32 n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, s32 b, s32 n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
struct Obj { char pad[0x10]; void* f10; S16 name; };
struct Self { char pad[0x4C]; Obj* f4C; };
extern "C" char D_007CE1D8[], D_007CE1E0[], D_007CE1E8[], D_007CE1F8[], D_007CE200[], D_007CE210[], D_007CE220[], D_007CE230[], D_007CE250[];
inline bool eq(S16& s, char* p) { return func_00100740(&s, p) == 0; }
extern "C" s32 func_002BC130(Self* self, void* L) {
    s32 top = func_00119AD0(L);
    if (top == 3) {
        char* str = 0;
        s32 lt = top < 3;
        if (!lt) sq_getstring(L, 3, &str);
        S16 s;
        func_000DCC90(&s, str);
        s32 k = 0;
        if (eq(s, D_007CE1D8)) k = 0;
        else if (eq(s, D_007CE1E0)) k = 1;
        else if (eq(s, D_007CE1E8)) k = 2;
        else if (eq(s, D_007CE1F8)) k = 3;
        else if (eq(s, D_007CE200)) k = 4;
        else if (eq(s, D_007CE210)) k = 5;
        else if (eq(s, D_007CE220)) k = 6;
        else if (eq(s, D_007CE230)) k = 7;

        Obj* o = self->f4C;
        if (o->f10) {
            S16* nm = &o->name;
            char* n = (nm->w0 & 1) ? nm->p : (char*)nm + 1;
            s32 v = 0;
            s32 lt2 = top < 2;
            if (!lt2) sq_getstring(L, 2, &v);
            CSDLIB_RCPtr_CSDLIB_CScene a(self->f4C->f10, n, v, k);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        func_000D2760(&s, -1);
        return 0;
    }
    return sq_throwerror(L, D_007CE250);
}
