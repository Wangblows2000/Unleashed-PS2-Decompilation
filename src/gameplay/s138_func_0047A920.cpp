#include "common.h"
extern "C" {
s32 func_00100740(void* p, void* s);
void func_00406C90(void* p, void* s);
void func_001F9760(void* p, void* s);
void func_00406DF0(void* p, void* v);
void func_00517E30(void* p, void* s);
void func_00406E40(void* p, void* v);
void func_001FA490(void* d, void* s);
void func_00406E90(void* p, void* v);
void func_00406400(void* p);
}
extern char D_007FDE50[]; extern char D_007FDD90[];
struct M { u32 w[16]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_00407310(void* r, void* a, int n);
extern "C" void func_0047A920(char* self) {
    for (int i = 2; i >= 0; i--) {
        if (*(u8*)(self + 0x440 + i)) {
            int* np = (int*)(self + 0x434 + i * 4);
            if (*np > 0) {
                char* e = self + i * 12;
                char* nm = e + 0x444;
                if (func_00100740(nm, D_007FDE50)) {
                    M q;
                    func_00407310(&q, self + 0x400, *np);
                    func_00406C90(self + 0x220, (*(u32*)nm & 1) ? *(void**)(e + 0x44C) : (void*)(e + 0x445));
                    { C_0084A2C0 a; func_001F9760(&a, self + 0x470 + i * 16); func_00406DF0(self + 0x220, &a); }
                    { C_0084A2C0 b; func_00517E30(&b, D_007FDD90 + i * 12); func_00406E40(self + 0x220, &b); }
                    M c;
                    func_001FA490(&c, &q);
                    func_00406E90(self + 0x220, &c);
                    func_00406400(self + 0x220);
                }
            }
        }
    }
}
