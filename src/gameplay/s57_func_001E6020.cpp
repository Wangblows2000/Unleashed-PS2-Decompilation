#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_0016DE60(void*);
extern "C" u8 func_001D7D80(f32, void*, void*, const CVector&);
extern "C" u8 func_001D8350(void*, void*, const CVector&, int);
extern "C" int func_001E6020(char* s) {
    *(int*)(s + 0x11F0) = 0;
    if (func_001D7D80(10.0f, s, s + 0x11F0, func_0016DE60(s))) {
        void* p = *(void**)(s + 0x11F0);
        if (func_001D8350(s, p, func_0016DE60(s), 0)) return 1;
    }
    return 0;
}
