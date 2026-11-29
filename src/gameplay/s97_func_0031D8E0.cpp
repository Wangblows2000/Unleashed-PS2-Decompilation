#include "common.h"
extern "C" void func_001ECFC0(void* a, void* b);
extern "C" void func_002BD140(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" u8 D_00854010[];
extern "C" u8 D_0084A2C0[];
extern "C" void* D_00872F48;
class V0 { public: virtual ~V0() {} };
struct R { u16 flag; s16 cnt; };
struct O { char pad[0x128]; void* vt; void* pad2[1]; R* r; V0* m; };
extern "C" void* func_0031D8E0(char* p, s16 f) {
    if (p) {
        *(void**)(p + 0x128) = D_00854010;
        if (*(V0**)(p + 0x16C)) {
            func_001ECFC0(D_00872F48, *(V0**)(p + 0x16C));
            V0* m = *(V0**)(p + 0x16C);
            if (m) {
                delete m;
                *(V0**)(p + 0x16C) = 0;
            }
        }
        R* r = *(R**)(p + 0x168) - 0;
        if (r) {
            if (*(u16*)((char*)r + 4)) {
                if (--*(s16*)((char*)r + 6) == 0) {
                    V0* d = (V0*)r; delete d;
                }
            }
            *(void**)(p + 0x168) = 0;
        }
        char* q = p + 0x130;
        if (q) *(void**)(p + 0x13C) = D_0084A2C0;
        func_002BD140(p, 0);
        if (f > 0) func_000D6BF0(p);
    }
    return p;
}
