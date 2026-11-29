#include "common.h"
extern "C" int func_000FD610(void*);
extern "C" void func_00343A90(void*, int);
extern "C" void func_003432D0(void*);
extern "C" void func_004B0170(void*);
struct S { char p[0x258]; char q[0x2C]; void* h; };
static inline void stop(char* s) {
    func_00343A90(*(void**)(s + 0x284), 0);
    *(u8*)(s + 0x615) = 0;
    func_003432D0(*(void**)(s + 0x284));
}
extern "C" void func_004B00A0(char* s) {
    if ((func_000FD610(s + 0x258) & 0xFF) != 0) {
        if (*(void**)(s + 0x284)) {
            if (*(u8*)(s + 0x611)) {
                stop(s);
            } else {
                int a = *(s16*)(s + 0x66A);
                if (a >= 0) {
                    if (a != *(s16*)(s + 0x66C)) {
                        stop(s);
                        func_004B0170(s);
                        func_00343A90(*(void**)(s + 0x284), 1);
                        *(u8*)(s + 0x615) = 1;
                    }
                } else {
                    if (a != *(s16*)(s + 0x66C)) stop(s);
                }
            }
        }
    }
}
