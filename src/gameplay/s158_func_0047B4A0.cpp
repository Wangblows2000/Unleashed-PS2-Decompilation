#include "common.h"
extern "C" s32 func_00680488();
extern "C" void func_00217220(void*);
extern "C" void BasicString_AssignCStr(void*, void*);
extern "C" void func_00477E60(void*);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" s32 D_008723FC;
extern "C" char D_007FDE50[];
extern "C" char D_007FDE68[];
extern "C" char D_007FE060[];
extern "C" s32 D_00766560[];
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007FE060, D_007FDE68, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[4]; };
struct E { char b[12]; };
struct T {
    char p0[0x514]; char o514[0x10]; char o524[0x18]; char o53c[0xC]; s32 z[3]; E e[3]; char o578[0xC]; char o584[0xC]; char o590[0xC];
    s32 n; s32 q; u8 f4; char p1[3]; u8 f5a8; char p2[3]; s32 r0, r1, r2, x5b8; char p3[4]; s32 x5c0, x5c4; char o5c8[0x18]; char o5e0[0xC];
};
extern "C" void func_0047B4A0(T* s) {
    s->f5a8 = 1;
    { s32 m = D_008723FC; s->r0 = func_00680488() % m; }
    { s32 m = D_008723FC; s->r1 = func_00680488() % m; }
    { s32 m = D_008723FC; s->r2 = func_00680488() % m; }
    s->x5b8 = 0; s->x5c0 = 0;
    s->x5c4 = 0;
    func_00217220(s->o524);
    BasicString_AssignCStr(s->o53c, D_007FDE50);
    for (int i = 0; i < 3; i++) {
        s->z[i] = 0;
        int j = i * 12; BasicString_AssignCStr((char*)(j + (int)s + 0x554), D_007FDE50);
    }
    BasicString_AssignCStr(s->o578, D_007FDE50);
    BasicString_AssignCStr(s->o584, D_007FDE50);
    BasicString_AssignCStr(s->o590, D_007FDE50);
    s->n = 0; s->q = 0; s->f4 = 0;
    s32* t = D_00766560;
    s->z[s->n] = t[s->r0]; s->n = s->n + 1;
    s->z[s->n] = t[s->r1]; s->n = s->n + 1;
    s->z[s->n] = t[s->r2]; s->n = s->n + 1;
    func_00477E60(s->o514);
    func_00217920(s->o5c8, D_007FE060);
    { CSDLIB_RCPtr_CSDLIB_CScene a(s->o5c8); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    BasicString_AssignCStr(s->o5e0, D_007FDE68);
}
