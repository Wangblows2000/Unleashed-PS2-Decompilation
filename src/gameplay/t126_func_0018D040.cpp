#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); } virtual ~C_0084A2C0() {} };
extern "C" char D_007C2DE0[];
extern "C" C_0084A2C0 func_00189010(char* s);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0& a);
extern "C" C_0084A2C0 func_00183250(char* s);
extern "C" f32 func_001F9300(C_0084A2C0* a, const C_0084A2C0& b);
extern "C" void func_0018BF80(char* s, int id, C_0084A2C0* a, C_0084A2C0* b, char* t);
extern "C" void func_0018C4C0(char* s, int id, void* a, C_0084A2C0* b, char* t);
extern "C" int func_0018D640(char* s, C_0084A2C0* b, char* e);
extern "C" void func_0018CA00(char* s, int id, f32 f);
extern "C" int func_0018D040(char* self, C_0084A2C0* p, f32 f) {
    C_0084A2C0 v(*p);
    C_0084A2C0 d = func_0016FF70(func_00189010(self));
    f32 r = func_001F9300(&d, func_00183250(self));
    if (r <= 0.0f) {
        func_0018BF80(self, 0x15, &v, &d, D_007C2DE0);
        if (*(u8*)(self + 0xC20) && func_0018D640(self, &d, self + 0xC30)) { func_0018CA00(self, 0x15, f); return 1; }
        func_0018C4C0(self, 0x16, p, &d, D_007C2DE0);
        if (*(u8*)(self + 0xC60) && func_0018D640(self, &d, self + 0xC70)) { func_0018CA00(self, 0x16, f); return 1; }
        func_0018C4C0(self, 0x17, p, &d, D_007C2DE0);
        if (*(u8*)(self + 0xCA0) && func_0018D640(self, &d, self + 0xCB0)) { func_0018CA00(self, 0x17, f); return 1; }
        func_0018C4C0(self, 0x18, p, &d, D_007C2DE0);
        if (*(u8*)(self + 0xCE0) && func_0018D640(self, &d, self + 0xCF0)) { func_0018CA00(self, 0x18, f); return 1; }
        func_0018C4C0(self, 0x19, p, &d, D_007C2DE0);
        if (*(u8*)(self + 0xD20) && func_0018D640(self, &d, self + 0xD30)) { func_0018CA00(self, 0x19, f); return 1; }
    }
    return 0;
}
