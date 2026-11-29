#include "common.h"
extern "C" void func_002A34D0(void* p);
extern "C" void func_002A3540(void* p, int a);
extern "C" void func_002A34F0(void* p, int f);
extern "C" void func_0067ECC8(void* p, int v, int n);
extern "C" void func_0067EB10(void* d, void* s, int n);
extern "C" char* func_00420340();
struct Bs { Bs() { func_002A34D0(this); } ~Bs() { func_002A34F0(this, 0); } };
class C_00854F68 : public Bs {
public:
    char pad[8];
    virtual void v0();
    char buf[0xA000];
    int f0, f1, f2, f3, f4;
    C_00854F68() { f4 = 0; func_0067ECC8(buf, 0, 0xA000); }
};
extern "C" void func_00365030(char* self, char* arg) {
    C_00854F68 a;
    a.f0 = 0; a.f1 = 0; a.f2 = 0; a.f3 = 0;
    func_002A3540(&a, *(int*)(arg + 0x14));
    func_0067EB10(self + 8, a.buf, 0xA000);
    int* p1 = (int*)(func_00420340() + 0x30D8);
    int* p2 = (int*)(func_00420340() + 0x30D4);
    int* p3 = (int*)(func_00420340() + 0x30D0);
    char* q = func_00420340();
    *(int*)(q + 0x30CC) = a.f0;
    *p3 = a.f1;
    *p2 = a.f2;
    *p1 = a.f3;
}
