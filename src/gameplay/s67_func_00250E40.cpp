#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[16]; };
extern "C" void func_0024ECA0(void*);
extern "C" int func_0010D300(void*);
extern "C" void func_001EDF90(int, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001EF1E0(void*, const C_0084A2C0&);
extern "C" W func_001F8B90(void*);
extern "C" void func_001EF2A0(void*, const W&);
extern "C" C_0084A2C0 func_001FA620(void*, void*);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" f32 func_0067B4B8(f32, f32);
extern char D_0087F7B0[];
extern char D_00880F30[];
extern int D_00872F48;
extern f32 D_00870320;
extern "C" void func_00250E40(char* p) {
    func_0024ECA0(p);
    if (*(int*)(p + 0x2DD0) < 0) {
        if (!func_0010D300(D_0087F7B0)) return;
    }
    char v[0x40];
    func_001EDF90(D_00872F48, v);
    func_001EF1E0(p, func_001F9D00(v));
    func_001EF2A0(p, func_001F8B90(v));
    func_000DB420(p + 0x460, func_001FA620(v, D_00880F30));
    f32 r = func_0067B4B8(-*(f32*)(p + 0x468), *(f32*)(p + 0x460));
    *(int*)(p + 0x3CC) = (int)(D_00870320 * r) + 0x4000;
}
