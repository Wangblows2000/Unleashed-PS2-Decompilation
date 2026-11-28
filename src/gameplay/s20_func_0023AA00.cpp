#include "common.h"
extern "C" void func_000D6BF0(void* p);
class UnkVirt_0023AA00 { public: virtual ~UnkVirt_0023AA00(); u16 f; s16 cnt; };
struct H { UnkVirt_0023AA00* r; };
extern "C" void func_0023AA00(char* self) {
    H* h = *(H**)(self + 0x18);
    if (h) {
        UnkVirt_0023AA00* r = h->r;
        if (r) {
            if (r->f) {
                if (--r->cnt == 0) delete r;
            }
            h->r = 0;
        }
        func_000D6BF0(h);
    }
}
