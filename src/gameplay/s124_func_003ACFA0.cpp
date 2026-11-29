#include "common.h"
extern "C" char* D_00872CE8;
extern "C" u8 D_00871C58;
extern "C" void func_000FE1A0(void*, void*);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" int func_000FD610(void*);
extern "C" int func_000FD720(void*);
extern "C" void* func_000EFEF0(void*);
extern "C" void func_000DA1A0(void*, int);
extern "C" void func_000DA330(void*, int, int, int);
extern "C" void func_000DAC00(void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* func_003457F0(void*, void*);
extern "C" void func_00345A40(void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct S {
    char b[0x1C]; int n; char pd[0x10];
    S(void* p) { func_000FE1A0(this, p); }
    ~S() { func_000FD0C0(this, -1); }
    char* at(int i) { return (char*)func_000FDA10(this, i); }
};
struct Obj { char pad[0xD0]; };
extern "C" void func_003ACFA0(char* self) {
    if (D_00872CE8) {
        S a(D_00872CE8 + 0xCC);
        if (!func_000FD610(&a) || !func_000FD720(&a)) return;
        {
            S b(func_000EFEF0(D_00872CE8));
            S d(func_000FDA10(func_000FDA10(&b, 6), 0));
            func_000DA1A0(self + 0xD40, d.n);
            for (unsigned i = 0; i < *(unsigned*)(self + 0xD40 + 4); i++)
                func_000DA330(self + 0xD40, i, *(int*)(d.at(i) + 0x14), 0);
            func_000DAC00(self + 0xD40);
            if (D_00871C58) {
                S e(b.at(9));
                if (*(void**)(self + 0x588) == 0) {
                    void* p = new Obj;
                    if (p) p = func_003457F0(p, *(void**)self);
                    *(void**)(self + 0x588) = p;
                    func_00345A40(p, &e);
                }
            }
        }
    }
}
