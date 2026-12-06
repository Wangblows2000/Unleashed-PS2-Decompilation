#include "common.h"
extern "C" u16 func_005341F0(u16 a, u16 b, s32 n);
extern "C" void func_0067EB10(void* dst, void* src, s32 n);
extern "C" u8* func_005343A0(u8* obj, u32* p) {
    u8* result = 0;
    u32 tag;
    do {
        u32 size;
        u8* data;
        tag = p[0];
        size = p[1];
        data = (u8*)(p + 2);
        switch (tag) {
        case 0x54525650:
            func_0067EB10(obj + 8, data, 8);
            *(u16*)(obj + 0xA) = func_005341F0(*(u16*)(obj + 8), *(u16*)(obj + 0xC), size - 8);
            result = data + 8;
            p = (u32*)(data + (size & ~3));
            break;
        case 0x58494247:
            func_0067EB10(obj, data, 8);
            p = (u32*)(data + (size & ~3));
            break;
        case 0x53504954:
        case 0x4D504954:
        case 0x53474552:
            p = (u32*)(data + (size & ~3));
            break;
        default:
            return 0;
        }
    } while (tag != 0x54525650);
    return result;
}
