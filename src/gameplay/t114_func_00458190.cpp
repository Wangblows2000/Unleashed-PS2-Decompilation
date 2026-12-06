#include "common.h"
extern "C" {
extern char D_007FBCA0[];
extern char D_007FBCC0[];
extern char D_007FBC40[];
extern char D_007FBD00[];
extern char D_007FBD10[];
extern char D_007FBCE0[];
extern char D_007FBCF0[];
extern u8 D_00872248;
extern f32 D_00872200;
extern f32 D_00872204;
void func_00217920(void*, char*);
void func_002194A0(void* d, void* s, char* a, char* b, s32 n);
void CSDLIB_RCPtrAbs_Construct2(const void* p, s32 f);
void func_00218A70(void*, char*, char*, s32);
void func_00219030(void*, char*, f32, f32);
}
inline f32 sx(f32 v) { return v * D_00872200; }
inline f32 sy(f32 v) { return D_00872204 * v; }
struct Bs { Bs(void* s, char* n) { func_002194A0(this, s, n, D_007FBC40, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
struct W { char pad[0xF0]; void* wF0; };
struct S { char pad[0x64]; s32 w64; char pad68[0xA0]; W* w108; };
extern "C" void func_00458190(S* self, s32 v) {
    func_00217920(self->w108->wF0, D_007FBCA0);
    CSDLIB_RCPtrAbs_Construct2(&(const CSDLIB_RCPtr_CSDLIB_CScene&)CSDLIB_RCPtr_CSDLIB_CScene(self->w108->wF0, D_007FBCA0), 0);
    if (D_00872248) {
        v = self->w64 - 3;
        func_00218A70(self->w108->wF0, D_007FBCA0, D_007FBD00, v);
        func_00218A70(self->w108->wF0, D_007FBCA0, D_007FBD10, v);
    } else {
        func_00218A70(self->w108->wF0, D_007FBCA0, D_007FBD00, v);
        func_00218A70(self->w108->wF0, D_007FBCA0, D_007FBD10, v);
    }
    CSDLIB_RCPtrAbs_Construct2(&(const CSDLIB_RCPtr_CSDLIB_CScene&)CSDLIB_RCPtr_CSDLIB_CScene(self->w108->wF0, D_007FBCC0), 0);
    func_00217920(self->w108->wF0, D_007FBCC0);
    func_00219030(self->w108->wF0, D_007FBCC0, sx(320.0f), sy(364.0f));
    char* tab[3] = { D_007FBCE0, D_007FBCF0, 0 };
    for (s32 i = 0; tab[i]; i++) {
        if (self->w64 == 3) {
            func_00218A70(self->w108->wF0, D_007FBCA0, tab[i], 0);
        } else {
            func_00218A70(self->w108->wF0, D_007FBCA0, tab[i], 1);
        }
    }
}
