#include "common.h"
class CVector;
extern "C" void func_001F9760(CVector* d, void* a);
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector() {} CVector(void* s) { func_001F9760(this, s); } };
extern "C" {
extern u8 D_007F9A60[];
void func_003D7DF0(void* a, void* b, void* c, void* d);
CVector func_001F9D00(void* a);
CVector func_000DB420(void* self, CVector v);
void func_004330A0(void* self, const CVector& v);
void func_00432F30(char* self) {
    char buf[0x40];
    func_003D7DF0(self + 0x1CC, D_007F9A60, buf, 0);
    func_000DB420(self + 0x220, func_001F9D00(buf));
    func_003D7DF0(self + 0x1CC, D_007F9A60, buf, self + 0xC0);
    func_000DB420(self + 0x230, func_001F9D00(buf));
    int i;
    self[0x240] = 0;
    for (i = 0; i < 4; i++) {
        if (*(s32*)(self + i * 4 + 0x1BC) == -1) break;
    }
    self[0x241] = i;
    func_004330A0(self, CVector(self + 0x230));
}
}
