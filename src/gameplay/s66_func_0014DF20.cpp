#include "common.h"
extern "C" char D_007AC108[];
extern "C" char D_007AC110[];
extern "C" char D_007AC118[];
extern "C" char D_007AC120[];
extern "C" char D_007AC128[];
extern "C" char D_007AC130[];
extern "C" char D_007AC138[];
extern "C" char D_007AC140[];
extern "C" char D_007AC150[];
extern "C" char D_007AC160[];
extern "C" char D_007AC170[];
extern "C" char D_007AC178[];
extern "C" char D_007AC180[];
extern "C" char D_007AC190[];
extern "C" char* func_0014DF20(u32 x) {
    switch (x & 0xFFFFFF) {
    case 0x1: return D_007AC108;
    case 0x2: return D_007AC110;
    case 0x4: return D_007AC118;
    case 0x8: return D_007AC120;
    case 0x10: return D_007AC128;
    case 0x20: return D_007AC130;
    case 0x40: return D_007AC138;
    case 0x400: return D_007AC140;
    case 0x100:
    case 0x200: return D_007AC150;
    case 0x80:
    case 0x800: return D_007AC160;
    case 0x1000: return D_007AC170;
    case 0x2000: return D_007AC150;
    case 0x4000: return D_007AC178;
    case 0x8000: return D_007AC180;
    case 0x10000: return D_007AC190;
    }
    return 0;
}
