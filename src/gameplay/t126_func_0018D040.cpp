#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector { public: f32 x, y, z; CVector(const CVector& o) { func_001F9760(this, &o); } virtual ~CVector() {} };
extern "C" char D_007C2DE0[];
extern "C" CVector func_00189010(char* s);
extern "C" CVector func_0016FF70(const CVector& a);
extern "C" CVector func_00183250(char* s);
extern "C" f32 func_001F9300(CVector* a, const CVector& b);
extern "C" void func_0018BF80(char* s, int id, CVector* a, CVector* b, char* t);
extern "C" void func_0018C4C0(char* s, int id, void* a, CVector* b, char* t);
extern "C" int func_0018D640(char* s, CVector* b, char* e);
extern "C" void func_0018CA00(char* s, int id, f32 f);
extern "C" int func_0018D040(char* self, CVector* p, f32 f) {
    CVector v(*p);
    CVector d = func_0016FF70(func_00189010(self));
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
