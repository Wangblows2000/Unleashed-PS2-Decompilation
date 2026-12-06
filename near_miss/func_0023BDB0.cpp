// near miss: 24/28, break branch gets beql+r=0 instead of beqz+nop to loop exit
#include "common.h"
extern "C" void func_00240BD0(void* p);
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" s32 func_0023BDB0(u8* s, const char* name) {
    while (s[0] != 0) {
        if (name == 0 || func_00681890(name, (const char*)(s + 0x48)) == 0) {
            void* p = *(void**)(s + 4);
            if (p != 0) {
                func_00240BD0(p);
                s[0x48] = 0;
                return 1;
            }
            break;
        }
        return 0;
    }
    return 0;
}
