#include "common.h"
struct W { u8 pad[4]; u16 lo : 14; u16 hi : 2; };
extern "C" void func_00539180(u8* p, u32 t) {
    u32 tag = *(u16*)(p + 2);
    s32 off = -1;
    s32 got = 0;
    if (tag == 0x5000) p += 0x20;
    u32 base = t >> 8;
    goto test;
body: {
        s32 n = *(u16*)p + 1;
        switch (tag) {
        case 0x1000: {
            W* w = (W*)(p + 0x20);
            if (!got) { off = base - w->lo; got = 1; }
            p += n << 4;
            w->lo += (u16)off;
            break;
        }
        case 0x3000:
            p += 0x10;
            break;
        }
    }
test:
    if ((tag = *(u16*)(p + 2)) != 0x6000) goto body;
}
