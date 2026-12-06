#include "common.h"
extern "C" void BasicString_AssignCStr(void* a, int b);
extern "C" int func_0051ED40(int n);
extern "C" int func_00108500(int n);
extern "C" void func_0067ECC8(int p, int a, int n);
extern "C" void func_005343A0(void* p, void* q);
extern "C" void func_005344D0(void* p);
extern "C" void func_0051EEE0(void* p, void* q, int a, int b, int c, int d, int e);
struct Sub { int f0; u16 f4; };
struct Hd { int f0; Sub* f4; };
extern "C" void NeParticle_Texture_vfunc02(char* self, int a1, char* q) {
    BasicString_AssignCStr(self, a1);
    int n = func_0051ED40(1);
    int h = func_00108500(n);
    *(int*)(self + 0xC) = h;
    func_0067ECC8(h, 0, n);
    Hd* hd = *(Hd**)(self + 0xC);
    hd->f0 = 1;
    Sub* s = (Sub*)((char*)hd + 8);
    (*(Hd**)(self + 0xC))->f4 = s;
    func_005343A0(s, q);
    func_005344D0(s);
    func_0051EEE0(s, q + 0x20, 1, 1, s->f0, s->f4, 1);
    *(int*)(self + 0x10) = 1;
    *(int*)(self + 0x14) = 1;
}
/* NeParticle_Texture_vfunc02 was func_00100DF0 (address 0x00100DF0); evidence: analysis/naming/names.csv */
