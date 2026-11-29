#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; };
class UnkVirt_0040B110 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" Q func_001F8B90(void* p);
extern "C" void* func_00109970(void* p, int n);
extern "C" void func_00212DD0(void* o, const C_0084A2C0& v);
extern "C" void func_00211690(void* o, const Q& v);
extern "C" void func_002119A0(void* o, void* v);
extern "C" void func_0020F470(void* o, f32 f);
extern "C" void func_0040BD20(void* p);
extern "C" char D_007C2DD0[];
extern "C" void func_0040B110(UnkVirt_0040B110* self) {
    char* s = (char*)self;
    func_00212DD0(func_00109970(self, 0), func_001F9D00(s + 0x290));
    void* o = func_00109970(self, 0);
    func_00211690(o, func_001F8B90(s + 0x290));
    func_002119A0(func_00109970(self, 0), D_007C2DD0);
    void* o2 = func_00109970(self, 0);
    func_0020F470(o2, self->v1());
    func_0040BD20(self);
}
