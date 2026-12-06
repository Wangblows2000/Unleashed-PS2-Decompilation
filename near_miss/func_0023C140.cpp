// near miss: 26/30, break branch gets beql+r=0 instead of beqz+nop to loop exit
#include "common.h"
extern "C" void func_00240DE0(void* p, void* q);
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" s32 func_0023C140(u8* s, void* q, const char* name) {
    while (s[0] != 0) {
        if (name == 0 || func_00681890(name, (const char*)(s + 0x48)) == 0) {
            void* p = *(void**)(s + 4);
            if (p != 0) {
                func_00240DE0(p, q);
                return 1;
            }
            break;
        }
        return 0;
    }
    return 0;
}
