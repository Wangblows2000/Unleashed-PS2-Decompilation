#include "common.h"
struct CC_001F94C0 { f32 x, y, z; CC_001F94C0(); };
class CVector { public: CC_001F94C0 m; virtual ~CVector() {} CVector() {} };
extern "C" f32 D_007F6D90[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F9760(void* d, void* s);
extern "C" int func_00409620(char* out, int i) {
    CVector t;
    t.m.x = 0; t.m.y = 0; t.m.z = D_007F6D90[i * 5];
    *(void**)(out + 0xC) = D_0084A2C0;
    func_001F9760(out, &t);
    return 0;
}
