#include "common.h"
extern "C" {
extern s32 D_0087F7C4[];
extern char D_007FA958[];
extern char D_007FA8B0[];
extern char D_007FA8A0[];
extern char D_007FA950[];
extern char D_007FA940[];
extern char D_007FA930[];
extern char D_007FA890[];
extern char D_007FA928[];
extern char D_007FA920[];
extern char D_007FA918[];
extern char D_007FA908[];
extern char D_007FA8F8[];
extern char D_007FA868[];
extern char D_007FA878[];
extern char D_007FA8C0[];
extern char D_007FA888[];
extern char D_007FA968[];
extern char D_007FA970[];
extern f32 D_00872154;
extern f32 D_00872158;
void func_00681230(void*, const char*, ...);
void func_002178B0(void*, const char*);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_00217920(void*, void*);
void func_00217B10(void*, void*, const char*);
void func_00217990(void*, void*, const char*);
void func_00217F80(void*, void*, const char*, f32, f32);
}
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FA8C0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00442B20(char* t) {
    char buf[0x28];
    if (D_0087F7C4[0] == 0) func_00681230(buf, D_007FA958);
    else func_00681230(buf, D_007FA868);
    func_002178B0(t + 0x80C, D_007FA878);
    CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x80C, buf);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    func_00217920(t + 0x80C, buf);
    func_00217B10(t + 0x80C, buf, D_007FA888);
    if (D_0087F7C4[0] == 0) {
        const char* n[9] = { D_007FA8F8, D_007FA908, D_007FA918, D_007FA920, D_007FA928, D_007FA890, D_007FA930, D_007FA940, 0 };
        int i = 0;
        goto test1;
    body1:
        func_00217990(t + 0x80C, buf, n[i]);
        i++;
    test1:
        if (n[i]) goto body1;
    } else {
        const char* n[7] = { D_007FA950, D_007FA8F8, D_007FA908, D_007FA890, D_007FA8A0, D_007FA8B0, 0 };
        int i = 0;
        goto test2;
    body2:
        func_00217990(t + 0x80C, buf, n[i]);
        i++;
    test2:
        if (n[i]) goto body2;
    }
    if (D_0087F7C4[0] == 0) func_00217F80(t + 0x80C, buf, D_007FA968, 0.0f, -D_00872154);
    else func_00217F80(t + 0x80C, buf, D_007FA970, 0.0f, -D_00872158);
}
