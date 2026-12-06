#include "common.h"
class CO_000FE1A0_000FD0C0 {
public:
    char pad[0x30];
    CO_000FE1A0_000FD0C0(const CO_000FE1A0_000FD0C0& o);
    ~CO_000FE1A0_000FD0C0();
};
typedef CO_000FE1A0_000FD0C0 Str;
struct Obj { char pad[0x1C]; s32 n; };
extern "C" Str* func_000FDA10(void* p, s32 i);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_002A3540(void* a, s32 b);
extern "C" s32 func_002F31C0();
extern "C" void func_003D2B80();
extern "C" void HeapStack_Push(s32 a);
extern "C" void HeapStack_Pop();
extern "C" Obj* func_000F0130(s32 a, s32 b);
extern "C" s32 func_00681230(char* d, const char* f, ...);
extern "C" s32 func_00681DD8(const char* a, const char* b, s32 n);
extern "C" void func_004031F0(Str s);
extern "C" s32 D_00872CE8;
extern "C" s32 D_0087F7BC[];
extern "C" char D_007C83B0[];
extern "C" char D_007C83B8[];
class CC_CEvilSonic {
public:
    char pad[0x3550];
    void* operator new(u32 n) { return func_000D6BD0(n); }
    CC_CEvilSonic(Str a, Str b, Str c, Str d);
};
extern "C" CC_CEvilSonic* CreateEvilSonic(void* p) {
    Str a(*func_000FDA10(p, 0));
    Str b(*func_000FDA10(p, 2));
    Str c(*func_000FDA10(p, 1));
    Str d(*func_000FDA10(p, 3));
    char buf[0x40];
    CC_CEvilSonic* o = new CC_CEvilSonic(a, b, c, d);
    if (o) {
        func_002A3540((char*)o + 0x1260, *(s32*)((char*)func_000FDA10(p, 4) + 0x14));
        *(s32*)((char*)o + 0x560) = func_002F31C0();
        func_002A3540(*(void**)((char*)o + 0x564), *(s32*)((char*)func_000FDA10(p, 5) + 0x14));
    }
    func_003D2B80();
    HeapStack_Push(0xB);
    Obj* obj = func_000F0130(D_00872CE8, D_0087F7BC[0]);
    s32 n = obj->n;
    for (s32 i = 0; i < n; i++) {
        func_00681230(buf, D_007C83B0, *(s32*)((char*)func_000FDA10(obj, i) + 8));
        if (func_00681DD8(buf, D_007C83B8, 0xE) == 0) {
            Str t(*func_000FDA10(obj, i));
            func_004031F0(t);
            break;
        }
    }
    HeapStack_Pop();
    return o;
}
/* CreateEvilSonic was func_0024B640 (address 0x0024B640); evidence: analysis/naming/names.csv */
