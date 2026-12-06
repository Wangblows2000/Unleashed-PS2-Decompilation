#include "common.h"
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" int func_00681890(void*, const char*);
extern "C" void func_00218D20(void*, void*, const char*, char*);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" char* D_00872F48;
extern "C" int D_0087F7C4[];
extern "C" char D_007F0518[];
extern "C" char D_007F0D20[];
extern "C" char D_007F0D30[];
extern "C" char D_007F0D40[];
extern "C" char D_007F0D50[];
extern "C" char D_007EFEE8[];
extern "C" char D_007F04F8[];
extern "C" char D_007F0D60[];
extern "C" char D_007F0D70[];
extern "C" char D_007F0D80[];
extern "C" char D_007F0D90[];
extern "C" char D_007F0DA0[];
extern "C" char D_007F0DB0[];
struct S { char pad[0x86C]; void* ui; char pad2[0xA50 - 0x870]; u32 val; };
extern "C" void func_003AEBC0(S* s, void* ctx) {
    char buf[0x20];
    u32* p = (u32*)(D_00872F48 + 0x11A8);
    u32 old = s->val;
    s32 v = *p;
    s->val = v;
    if (v < 0) s->val = 0;
    if (D_0087F7C4[0] == 0) {
        func_00681230(buf, D_007F0518, p[1]);
        func_00218D20(s->ui, ctx, D_007F0D20, buf);
        if (old != *p) {
            if (old < *p) {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->ui, ctx, D_007F0D30, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                func_00681230(buf, D_007F0518, old);
                func_00218D20(s->ui, ctx, D_007F0D40, buf);
                func_00681230(buf, D_007F0518, *p);
                func_00218D20(s->ui, ctx, D_007F0D50, buf);
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->ui, ctx, D_007EFEE8, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                func_00681230(buf, D_007F0518, *p);
                func_00218D20(s->ui, ctx, D_007F0D40, buf);
                func_00218D20(s->ui, ctx, D_007F0D50, buf);
            }
        }
        if (*(int*)(D_00872F48 + 0x34)) {
            func_00681230(buf, D_007F0518, *p);
            func_00218D20(s->ui, ctx, D_007F0D40, buf);
            func_00218D20(s->ui, ctx, D_007F0D50, buf);
        }
    } else {
        char b1[0x20];
        char b2[0x20];
        char b3[0x20];
        if (func_00681890(ctx, D_007F04F8) == 0) {
            func_00681230(b1, D_007F0D60);
            func_00681230(b2, D_007F0D70);
            func_00681230(b3, D_007F0D80);
        } else {
            func_00681230(b1, D_007F0D90);
            func_00681230(b2, D_007F0DA0);
            func_00681230(b3, D_007F0DB0);
        }
        func_00681230(buf, D_007F0518, p[1]);
        func_00218D20(s->ui, ctx, b3, buf);
        if (old != *p) {
            if (old < *p) {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->ui, ctx, D_007F0D30, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                func_00681230(buf, D_007F0518, old);
                func_00218D20(s->ui, ctx, b1, buf);
                func_00681230(buf, D_007F0518, *p);
                func_00218D20(s->ui, ctx, b2, buf);
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->ui, ctx, D_007EFEE8, 1);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                func_00681230(buf, D_007F0518, *p);
                func_00218D20(s->ui, ctx, b1, buf);
                func_00218D20(s->ui, ctx, b2, buf);
            }
        }
        if (*(int*)(D_00872F48 + 0x34)) {
            func_00681230(buf, D_007F0518, *p);
            func_00218D20(s->ui, ctx, b1, buf);
            func_00218D20(s->ui, ctx, b2, buf);
        }
    }
}
