#include "common.h"
class UnkVirt_004D84C0 { public: virtual void v0(); virtual void v1(); virtual void v2(int a); };
struct F3 { f32 x, y, z; };
extern F3 D_007677B0;
extern F3 D_007677C0;
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" void func_004D84C0(char* self, void* h) {
    F3 a = D_007677B0;
    F3 b = D_007677C0;
    char* r = func_000FDA10(func_000FDA10(h, 0), ((int*)&a)[*(int*)(self + 0x5C0)]);
    ((UnkVirt_004D84C0*)(self + 0x370))->v2(*(int*)(r + 0x14));
    func_000DA520(self + 0x4B0, self + 0x370, func_000FDA10(h, 1));
    r = func_000FDA10(func_000FDA10(h, 0), ((int*)&b)[*(int*)(self + 0x5C0)]);
    ((UnkVirt_004D84C0*)(self + 0x6F0))->v2(*(int*)(r + 0x14));
    func_000DA520(self + 0x830, self + 0x6F0, func_000FDA10(h, 1));
}
