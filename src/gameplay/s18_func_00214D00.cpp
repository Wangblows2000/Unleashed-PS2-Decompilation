#include "common.h"
extern "C" char* func_00214F20(void*);
extern "C" void func_0054A390(void*, s32);
extern "C" void func_0054A490(void*);
extern "C" void func_001F1850(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA500(void*, void*, void*);
struct B64 { char b[0x40]; };
struct G { char* p; ~G() { if (p) func_0054A490(p + 0x68); } };
extern "C" void func_00214D00(char* o, void* d) {
    G g;
    g.p = func_00214F20(o);
    if (g.p) func_0054A390(g.p + 0x68, 1);
    B64 a;
    func_001F1850(&a, func_00214F20(o) + 0xE0);
    func_001FA490(d, &a);
    B64 b;
    func_001FA500(&b, d, o + 0x70);
    func_001FA490(d, &b);
}
