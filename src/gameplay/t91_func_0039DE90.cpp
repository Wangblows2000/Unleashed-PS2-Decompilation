#include "common.h"
struct Str {
    u32 w;
    u32 size;
    char* data;
    Str(const Str& o);
    const char* c_str() const { return (w & 1) ? data : (const char*)this + 1; }
};
extern "C" const char* D_00871BC4;
extern "C" char D_007EFA80[];
extern "C" char D_007EFBB0[];
extern "C" char D_007EFB50[];
extern "C" char D_007EFB60[];
extern "C" Str func_0039CFB0(char* s, u32 i);
extern "C" Str func_0039D020(char* s, u32 i);
extern "C" void func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_00218D20(char* p, const char* a, const char* b, char* c);
extern "C" void func_000D2760(Str* s, s32 f);
extern "C" void func_0039DB40(char* s);
extern "C" void func_0039D270(char* s);
extern "C" void func_00217920(void* a, const char* b);
extern "C" void func_002194A0(void* d, void* a, const char* b, const char* c, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_00850390[];
struct Loc { void* vp; int p; };
extern "C" void func_0039DE90(char* s) {
    Loc l;
    for (u32 i = 0; i < 8; i++) {
        Str a = func_0039CFB0(s, i);
        Str b = func_0039D020(s, i);
        char buf[0x28];
        func_00681230(buf, D_00871BC4, 0, 0, 0);
        func_00218D20(s + 0x83C, a.c_str(), b.c_str(), buf);
        func_000D2760(&b, -1);
        func_000D2760(&a, -1);
    }
    char buf2[0x20];
    func_00681230(buf2, D_00871BC4, 0, 0, 0);
    func_00218D20(s + 0x83C, D_007EFA80, D_007EFBB0, buf2);
    func_0039DB40(s);
    func_0039D270(s);
    func_00217920(s + 0x7DC, D_007EFB50);
    func_002194A0(&l, s + 0x7DC, D_007EFB50, D_007EFB60, 1);
    l.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&l, 0);
}
