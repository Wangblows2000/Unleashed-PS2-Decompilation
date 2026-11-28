#include "common.h"
class V { public: virtual ~V() {} };
extern "C" void func_001F5DE0(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" void func_00116BF0(void*);
extern "C" void func_00118F40(void*);
extern "C" void func_001167C0(void*);
extern void* D_00872F70;
extern void* D_00872F78;
extern V* D_00872F74;
static inline void in(void* t) { if (t) func_001F5DE0(t, 0); }
static inline void dd(void* t) { if (t) { in(t); func_000D6BF0(t); } }
extern "C" void func_001F5800() {
    if (D_00872F70) {
        void* s = D_00872F78;
        if (s) { dd(s); D_00872F78 = 0; }
        func_00116BF0(D_00872F70);
        func_00118F40(D_00872F70);
        delete D_00872F74;
        D_00872F74 = 0;
        void* t = D_00872F70;
        D_00872F70 = 0;
        func_001167C0(t);
    }
}
