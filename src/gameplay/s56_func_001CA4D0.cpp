#include "common.h"
class Rc { public: virtual ~Rc() {} u16 h4; s16 h6; };
extern "C" void func_001CA4D0(char* s) {
    for (int i = 0; i < 4; i++) {
        char* b = s + i * 0x60;
        int* e = (int*)(b + 0x3C0);
        if (*e != -1) {
            Rc* p = *(Rc**)(b + 0x410);
            if (p->h4 != 0) {
                if (--p->h6 == 0) delete p;
            }
            *e = -1;
        }
    }
}
