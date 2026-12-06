#include "common.h"
extern "C" char D_007F06F0[];
extern "C" char D_007EFED0[];
extern "C" char D_007F0E10[];
extern "C" char D_007EFED8[];
extern "C" char D_007F0E38[];
extern "C" char D_007F0E28[];
extern "C" char D_007F0E20[];
extern "C" char D_007EFEE8[];
extern char* D_00872F48;
extern u32 D_00873478;
extern f32 D_00871C70;
extern "C" int func_00217440(int, char*, char*);
extern "C" int func_00217530(int, char*, char*);
extern "C" int func_002173B0(int, char*);
extern "C" void func_002194A0(void* d, int s, char* a, char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002C5C30(int, int, int, int);
struct Bs { Bs(int s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(int s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; void go() { CSDLIB_RCPtrAbs_Construct2(this, 0); } };
extern "C" void func_003AF8C0(char* o) {
    if (func_00217440(*(int*)(o + 0x86C), D_007F06F0, D_007EFED0)) return;
    if (func_00217530(*(int*)(o + 0x86C), D_007F0E10, D_007EFED8)) {
        CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(o + 0x86C), D_007F0E10, D_007F0E38).go();
    }
    if (*(int*)(D_00872F48 + 0x34) == 0) {
        f32 f = *(f32*)(D_00872F48 + 0x11A4);
        if (f < D_00871C70) {
            u32 u = f;
            if (D_00873478 != u) {
                D_00873478 = u;
                func_002C5C30(0xB03A9, 0x10, 1, 0);
            }
            if (!func_00217440(*(int*)(o + 0x86C), D_007F06F0, D_007F0E28)) {
                if (!func_00217440(*(int*)(o + 0x86C), D_007F06F0, D_007F0E20)) {
                    CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(o + 0x86C), D_007F06F0, D_007F0E20).go();
                } else if (func_002173B0(*(int*)(o + 0x86C), D_007F06F0)) {
                    CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(o + 0x86C), D_007F06F0, D_007F0E28).go();
                }
            } else if (func_002173B0(*(int*)(o + 0x86C), D_007F06F0)) {
                CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(o + 0x86C), D_007F06F0, D_007F0E28).go();
            }
        } else {
            char* tab[3] = { D_007F0E20, D_007F0E28, 0 };
            for (int i = 0; tab[i]; i++) {
                if (func_00217440(*(int*)(o + 0x86C), D_007F06F0, tab[i])) {
                    CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(o + 0x86C), D_007F06F0, D_007EFEE8).go();
                }
            }
        }
    }
}
