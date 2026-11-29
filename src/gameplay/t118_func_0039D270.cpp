#include "common.h"
struct CD_000D2760 {
    u32 w0; char c[4]; char* p;
    CD_000D2760(const CD_000D2760&);
    ~CD_000D2760();
    char* c_str() { return (w0 & 1) ? p : (char*)this + 1; }
};
extern "C" {
CD_000D2760 func_0039CFB0(void* self, u32 i);
CD_000D2760 func_0039D190(void* self, u32 i);
CD_000D2760 func_0039D200(void* self, u32 i);
CD_000D2760 func_0039D0A0(void* self, u32 i);
void func_002178B0(void* p, char* s);
void func_00218350(void* p, char* s, int n);
}
static inline void add2(char* p, const CD_000D2760& s) { func_002178B0(p, ((CD_000D2760&)s).c_str()); func_00218350(p, ((CD_000D2760&)s).c_str(), 0); }
extern char D_007EFA40[]; extern char D_007EFA50[]; extern char D_007EFA60[]; extern char D_007EFA70[];
extern char D_007EFA80[]; extern char D_007EFA90[]; extern char D_007EFAA0[]; extern char D_007EFAB0[]; extern char D_007EFAC0[];
extern "C" void func_0039D270(char* self) {
    u32 i;
    for (i = 0; i < 8; i++) {
        func_002178B0(self + 0x83C, func_0039CFB0(self, i).c_str());
    }
    func_002178B0(self + 0x83C, D_007EFA40);
    for (i = 0; i < 8; i++) {
        func_002178B0(self + 0x83C, func_0039D190(self, i).c_str());
    }
    for (i = 0; i < 3; i++) {
        add2(self + 0x7F4, func_0039D200(self, i));
    }
    func_002178B0(self + 0x7F4, D_007EFA50);
    func_002178B0(self + 0x7F4, D_007EFA60);
    func_002178B0(self + 0x7F4, D_007EFA70);
    for (i = 0; i < 4; i++) {
        func_002178B0(self + 0x83C, func_0039D0A0(self, i).c_str());
    }
    for (i = 0; i < 8; i++) {
        CD_000D2760 s = func_0039CFB0(self, i);
        func_002178B0(self + 0x83C, s.c_str());
    }
    func_002178B0(self + 0x83C, D_007EFA80);
    func_002178B0(self + 0x83C, D_007EFA90);
    func_002178B0(self + 0x83C, D_007EFAA0);
    func_002178B0(self + 0x83C, D_007EFAB0);
    func_002178B0(self + 0x83C, D_007EFAC0);
}
