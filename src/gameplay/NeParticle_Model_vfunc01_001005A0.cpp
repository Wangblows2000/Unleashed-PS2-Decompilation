#include "common.h"
extern "C" void func_000DCC90(void* d, int n);
extern "C" void BasicString_AssignCStr(void* a, int b);
extern "C" void* func_00108810(void* p);
extern "C" int func_00108500(void* p);
extern "C" void func_001087A0(void* p, int v);
extern "C" void func_00108680(void* p, int a, int b);
extern "C" void func_000D2760(void* p, int f);
struct Str { u32 flag; char buf[4]; void* ptr; };
extern "C" void NeParticle_Model_vfunc01(char* self, int n) {
    Str s;
    func_000DCC90(&s, n + 3);
    BasicString_AssignCStr(self, n);
    *(int*)(self + 0xC) = func_00108500(func_00108810((s.flag & 1) ? s.ptr : (void*)((char*)&s + 1)));
    func_001087A0((s.flag & 1) ? s.ptr : (void*)((char*)&s + 1), *(int*)(self + 0xC));
    func_00108680(self + 0x10, 0, *(int*)(self + 0xC));
    func_000D2760(&s, -1);
}
/* NeParticle_Model_vfunc01 was func_001005A0 (address 0x001005A0); evidence: analysis/naming/names.csv */
