#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F11E0(void* p);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
struct S { char pad[0xC]; f32 f; char pad2[0x18]; char* g; };
struct D { char pad[0x20]; int f20; f32 f24; };
extern "C" void func_001F13B0(char* self, char* o) {
    func_000DB420(self, func_001F11E0(o + 0x10));
    func_000DB420(self + 0x10, func_001F11E0(o));
    ((D*)self)->f24 = ((S*)o)->f;
    char* g = ((S*)o)->g;
    ((D*)self)->f20 = *(int*)(g + *(s8*)(g + 0x10) + 0xC);
}
