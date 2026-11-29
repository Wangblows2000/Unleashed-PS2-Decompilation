#include "common.h"
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_000D6BF0(void*);
class K { public: char pad[0x1C]; virtual ~K(); };
struct O { char pad[0x34]; K* k; };
extern "C" u8 D_00873358;
extern "C" u8 D_00871A38;
extern "C" O* func_003309A0(O* t, s16 f) {
    if (t) {
        if (D_00873358) {
            K* p = t->k;
            if (p) {
                if (p) {
                    delete p;
                    t->k = 0;
                }
                t->k = 0;
            }
        }
        if (D_00871A38) {
            u16* q = (u16*)t->k;
            if (q) {
                q[2] |= 1;
                t->k = 0;
            }
        }
        func_000FD0C0(t, -1);
        if (f > 0) func_000D6BF0(t);
    }
    return t;
}
