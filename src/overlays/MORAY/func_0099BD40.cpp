#include "common.h"
struct P { u8 p[0x14]; s32 w14; };
extern "C" P* func_000FDA10(void*, s32);
extern "C" void func_003D7B70(void*, s32, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D85F0(void*, s32);
extern "C" void func_003D8610(void*, void*);
extern "C" void func_003D8620(void*, void*);
extern "C" void func_0099BD40(u8* s, void* h) {
    func_003D7B70(s + 0x174, func_000FDA10(func_000FDA10(h, 0), 0)->w14, 1);
    func_000DA540(s + 0x194, s + 0x174, func_000FDA10(h, 1));
    func_003D85F0(s + 0x1AC, func_000FDA10(func_000FDA10(h, 2), 0)->w14);
    func_003D8610(s + 0x1AC, s + 0x174);
    func_003D8620(s + 0x1AC, s + 0x174);
    func_003D7B70(s + 0x1BC, func_000FDA10(func_000FDA10(h, 0), 1)->w14, 1);
    func_000DA540(s + 0x1DC, s + 0x1BC, func_000FDA10(h, 1));
    func_003D85F0(s + 0x1F4, func_000FDA10(func_000FDA10(h, 2), 1)->w14);
    func_003D8610(s + 0x1F4, s + 0x1BC);
    func_003D8620(s + 0x1F4, s + 0x1BC);
}
