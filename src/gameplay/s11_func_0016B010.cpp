#include "common.h"
class UnkVirt_0016B010 { public: virtual ~UnkVirt_0016B010(); };
class UnkVirt2_0016B010 { public: char pad[0x18]; virtual ~UnkVirt2_0016B010(); };
struct W { char pad[0x114]; UnkVirt_0016B010* a; void* b; UnkVirt2_0016B010* c; };
extern "C" void func_00388DD0(void* p, s32 f);
extern "C" void func_0016B010(W* w) {
    if (w->a) { delete w->a; w->a = 0; }
    if (w->b) { func_00388DD0(w->b, 1); w->b = 0; }
    if (w->c) { delete w->c; w->c = 0; }
}
