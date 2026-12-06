#include "common.h"
extern "C" void func_00218A10(void* d);
extern "C" int func_00286520(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void* func_002864C0(void* p);
extern "C" int func_00286EE0(void* p);
extern "C" void func_00286F00(void* p, int a, void* o, int c);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" u8 D_00850390[];
extern "C" u8 D_007C5300[];
struct Loc { void* vp; int p; };
extern "C" int func_00219270(void* self) {
    char buf[0x108];
    Loc a;
    func_00218A10(&a);
    if (!func_00286520(&a)) {
        func_000DCC90(self, D_007C5300);
        a.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        return 0;
    }
    int s = func_00286EE0(func_002864C0(&a));
    func_00286F00(func_002864C0(&a), s, buf, 0xFF);
    func_000DCC90(self, buf);
    a.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    return 0;
}
