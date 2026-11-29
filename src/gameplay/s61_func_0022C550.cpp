#include "common.h"
extern "C" void func_001FB590(void* a, void* b);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_00201C40(void* a, void* b);
extern "C" void func_000D2760(void* d, int f);
extern "C" void func_001ECFB0(void* a, void* b);
extern "C" u8 D_007C61D0[];
extern "C" void* D_00872F48;
class R { public: virtual ~R(); char pad[0x0]; };
struct H { void* vp; u16 a; s16 cnt; };
extern "C" void func_0022C550(void* self, H* h) {
    func_001FB590(self, h);
    if (h->a) {
        if (--h->cnt == 0) {
            delete (R*)h;
        }
    }
    char s[16];
    func_000DCC90(s, D_007C61D0);
    func_00201C40(self, s);
    func_000D2760(s, -1);
    func_001ECFB0(D_00872F48, self);
}
