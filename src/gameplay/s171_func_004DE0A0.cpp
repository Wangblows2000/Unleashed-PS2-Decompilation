#include "common.h"
struct L4DE0A0 { char b[0x2C]; s32 a; s32 c; };
extern "C" void func_00265B20(void* buf, int size, int flags, void* owner);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_GimMissTreasureItem { public: char pad[0x210]; CC_GimMissTreasureItem(L4DE0A0* d); void* operator new(unsigned int n) { return func_000D6BD0(n); } };
extern "C" CC_GimMissTreasureItem* func_004DE0A0(void* owner, s32 v) {
    L4DE0A0 d;
    func_00265B20(&d, 0x34, 0x10060001, owner);
    d.c = v;
    d.a = 0;
    return new CC_GimMissTreasureItem(&d);
}
