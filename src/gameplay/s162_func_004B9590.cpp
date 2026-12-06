#include "common.h"
extern "C" char D_00880E70[];
extern "C" char D_00898450[];
extern "C" char* D_008730B0;
extern "C" char D_008730B4;
extern "C" char D_00803140[];
extern "C" char D_00802F10[];
extern "C" char D_00802F20[];
extern "C" char D_00802F30[];
extern "C" char D_00802F40[];
extern "C" char D_00803000[];
extern "C" char D_00802D90[];
extern "C" char D_00802EB8[];
extern "C" void MovieManager_Construct(void* p);
extern "C" void MovieManager_Destruct();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void LoadNcpFilesFromArchive(void* p, void* a);
extern "C" void* func_00222FE0(void* p, void* a);
extern "C" void func_00216E00(void* p, void* a);
extern "C" void func_000FD190(void* p);
extern "C" void func_00216F00(void* p);
extern "C" void func_00217140(void* p);
extern "C" void func_00217220(void* p);
extern "C" void func_00681230(char* d, const char* s);
extern "C" void func_00218D20(void* p, void* a, void* b, char* c);
extern "C" void func_0023B930(void* p);
extern "C" void func_0023B8E0(void* p, int a);
extern "C" void func_0023B9F0(void* p, void* l, int n);
extern "C" void* func_000D6BD0(int n);
extern "C" void* TCredit_Construct(void* p);
extern "C" int func_00217A50(void* p, void* a);
extern "C" void func_002178B0(void* p, void* a);
struct L {
    int a, b, c, d, e, f, g, h;
    L() { func_0023B930(this); }
    ~L() { func_0023B8E0(this, -1); }
};
static inline char* inst() {
    if (D_008730B0 == 0) {
        if (D_008730B4 == 0) {
            MovieManager_Construct(D_00880E70);
            func_00539F80(D_00880E70, MovieManager_Destruct, D_00898450);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
extern "C" void func_004B9590(char* s) {
    char buf[16];
    char* q = s + 0x18C;
    LoadNcpFilesFromArchive(q, s + 0x2B8);
    func_00216E00(s + 0x2E4, func_00222FE0(q, D_00803140));
    func_000FD190(s + 0x2B8);
    func_00216F00(s + 0x2E4);
    func_00217140(s + 0x2E4);
    func_00217220(s + 0x2E4);
    int m = *(int*)(s + 0x624);
    if (m == 0) func_00681230(buf, D_00802F10);
    else if (m == 1) func_00681230(buf, D_00802F20);
    else if (m == 2) func_00681230(buf, D_00802F30);
    else if (m == 3) func_00681230(buf, D_00802F40);
    func_00218D20(s + 0x2E4, D_00803000, D_00802D90, buf);
    L l;
    l.a = 1;
    l.b = 0x200;
    l.c = 0x168;
    l.f = 3;
    func_0023B9F0(inst(), &l, 0xB);
    if (*(void**)(s + 0x19C) == 0) {
        void* p = func_000D6BD0(0x4B8);
        if (p) p = TCredit_Construct(p);
        *(void**)(s + 0x19C) = p;
    }
    if (!func_00217A50(s + 0x240, D_00802EB8)) func_002178B0(s + 0x240, D_00802EB8);
}
