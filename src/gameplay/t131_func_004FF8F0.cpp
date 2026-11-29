#include "common.h"
extern "C" void func_006584E0(int);
extern "C" void func_00658510(int);
extern "C" void func_00673268(char* p, u32 a);
extern "C" void func_00672898(int, int);
#define GS(o) (*(volatile u64*)(0x12000000 + (o)))
extern "C" void func_004FF8F0(char* p, int y, u32 a, u32 b) {
    char* q = p + 0x130;
    char* r = p + 0x30;
    u16 f;
    u32 fbp, fbw, psm, magh;
    u32 inter;
    if (a & 1) f = *(u16*)(q + 0x60) & 0x1FF;
    else f = *(u16*)(q + 0x1D0) & 0x1FF;
    fbp = f;
    fbw = *(u8*)(q + 0x62) & 0x3F;
    psm = *(u8*)(q + 0x63) & 0x3F;
    inter = *(u16*)(r + 0x12) < 0x101;
    switch (fbw) {
    case 5: magh = 7; break;
    case 8: magh = 4; break;
    case 10: magh = 3; break;
    }
    if (b & 1) func_00658510(0);
    else func_006584E0(0);
    func_00673268(q, a);
    func_00672898(0, 0);
    if (*(u16*)(r + 2) != 0x50) {
        GS(0) = 0x7F23;
        u64 fb = ((u64)psm << 15) | ((u64)fbp | ((u64)fbw << 9));
        GS(0x90) = fb;
        GS(0x70) = fb;
        switch (*(u16*)(r + 2)) {
        case 2: {
            u64 m = (u64)magh << 23;
            u64 h = 0x1BF9FFull << 32;
            GS(0xA0) = m | (0x3227C | h);
            if (*(u16*)r == 1) GS(0x80) = ((s64)(y + 0x32) << 12) | 0x27C | m | h;
            else GS(0x80) = ((s64)(y + 0x19) << 12) | 0x27C | m | (0xDF9FFull << 32);
            break; }
        case 3: {
            u64 m = (u64)magh << 23;
            u64 h = 0x1FF9FFull << 32;
            GS(0xA0) = m | (0x48290 | h);
            if (*(u16*)r == 1) GS(0x80) = ((s64)(y + 0x48) << 12) | 0x290 | m | h;
            else GS(0x80) = ((s64)(y + 0x24) << 12) | 0x290 | m | (0xFF9FFull << 32);
            break; }
        }
    } else {
        u64 fb = ((u64)psm << 15) | ((u64)fbp | ((u64)fbw << 9));
        GS(0) = 0xFFA1;
        GS(0x70) = fb;
        GS(0x80) = ((u64)(magh >> 1) << 23) | 0x32138 | ((u64)inter << 27) | (0x1BF4FFull << 32);
    }
    GS(0xD0) = 0;
}
