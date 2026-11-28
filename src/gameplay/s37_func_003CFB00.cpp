#include "common.h"
extern "C" void func_00109270(void* a);
extern "C" void func_00108F90(void* a);
class UnkVirt_003CFB00 { public: virtual ~UnkVirt_003CFB00() {} };
class W : public UnkVirt_003CFB00 { public: u16 a; s16 b; };
extern "C" void func_003CFB00(char* self) {
    func_00109270(self);
    func_00108F90(self);
    W* p = *(W**)(self + 0x1E0);
    if (p) {
        if (p->a) {
            p->b = p->b - 1;
            if (p->b == 0) delete p;
        }
        *(W**)(self + 0x1E0) = 0;
    }
}
