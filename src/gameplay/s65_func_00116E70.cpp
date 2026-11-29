#include "common.h"
extern "C" void* func_0013EAD0(u32);
extern "C" void func_00149E70(void*, void*);
extern "C" void func_001576B0(void*, void*);
extern "C" u8 D_0084B1E0[], D_0084B0A0[], D_0084B1B0[], D_0084B110[];
class RC { public: virtual void v0(); virtual void v1(); int rc; };
struct H {
    u32 flags; RC* p;
    ~H() { if (flags & 0x8000000) { if (--p->rc == 0) p->v1(); } }
};
struct O { RC r; char pad[0x40]; };
extern "C" void* func_00116E70(char* self, int n) {
    char* s0 = *(char**)(self + 0x80);
    char* o = (char*)func_0013EAD0((u32)(n - 1) + 0x2C);
    if (o) {
        *(void**)o = D_0084B1E0; *(int*)(o+4) = 0; *(int*)(o+8) = 0;
        *(void**)o = D_0084B0A0;
        *(void**)o = D_0084B1B0;
        *(void**)o = D_0084B110;
        *(int*)(o+0x18) = 0; *(int*)(o+0x20) = 0;
        *(int*)(o+0xC) = 0; *(int*)(o+0x10) = 0;
        *(void**)(o+0x14) = s0;
        func_00149E70(s0 + 0x3C, o);
    }
    *(int*)(o+0x1C) = n; *(int*)(o+0x24) = 0;
    {
    H h; h.flags = 0xA000080; h.p = (RC*)o;
    if (h.flags & 0x8000000) h.p->rc++;
    func_001576B0(self, &h);
    }
    return o + 0x28;
}
