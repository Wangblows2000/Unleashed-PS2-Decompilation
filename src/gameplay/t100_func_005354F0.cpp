#include "common.h"
struct P8 { s32 a, b; };
extern "C" void* func_005343A0(void* p);
extern "C" s32 func_00535730(void* p);
extern "C" void* func_0067DDF8(s32 a, s32 n);
extern "C" void* func_00536100(void* p);
extern "C" void* func_00535AC0(void* p);
extern "C" void func_0067E008(void* p);
extern "C" s32 func_00535DC0(void* p);
extern "C" P8 func_00535E10(void* p, void* q);
extern "C" void func_005360F0(void* p, void* o, s32 a, s32 b, void* c, void* d);
extern "C" void func_00535080(void* m, void** h, void* p, void* s, void* o);
extern "C" void func_00538E40(void* m);
extern "C" s32 func_005354F0(char* p1, void* p2, u16* p3, void* p4, void* p5, void* p6) {
    void* h;
    void* s = func_005343A0(p1);
    if (s == 0) s = p2;
    if (p3 != 0) {
        *(u16*)(p1 + 8) = p3[0];
        *(u16*)(p1 + 0xC) = p3[2];
        *(u16*)(p1 + 0xE) = p3[3];
        *(u16*)(p1 + 0xA) = p3[1];
    }
    void* mem = h = func_0067DDF8(0x10, (func_00535730(p1) - 1) * 0x70 + 0xB0);
    if (mem == 0) return -1;
    void* o = func_00535AC0(func_00536100(p1));
    if (o == 0) {
        func_0067E008(mem);
        return -1;
    }
    if (func_00535DC0(p1)) {
        const P8& pr = func_00535E10(p1, p6);
        func_005360F0(p1, o, pr.a, pr.b, p4, p5);
    } else {
        func_005360F0(p1, o, 0, 0, p4, p5);
    }
    func_00535080(mem, &h, p1, s, o);
    func_00538E40(mem);
    func_0067E008(mem);
    return 1;
}
