#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 C;
struct It { char pad[4]; u16 f; };
extern "C" {
C func_001F9D00(void* s);
C func_001F9C80(void* s);
C func_001F93C0(const C& a);
C func_0016F6D0(const C& a, f32 k);
C func_000ED300(const C& a, const C& b);
s32 func_004C9000(void* s);
void func_004C96F0(void* s, C* e);
void* func_000D6BD0(u32 n);
void GimRing_Construct2(void* p, C* e, s32 z);
extern u8 D_0085C210[];
extern u8 D_0085C240[];
void func_004C8E80(char* self) {
    for (u32 i = 0; i < *(u32*)(self + 0x19C); i++) {
        It** pp = (It**)(self + i * 4 + 0x1B0);
        It* p = *pp;
        if (p != 0 && (p->f & 1)) *pp = 0;
    }
    if (!func_004C9000(self)) return;
    for (s32 j = 0; j < *(u32*)(self + 0x19C); j++) {
        void** slot = (void**)(self + j * 4 + 0x1B0);
        if (*slot == 0) {
            C e = func_000ED300(func_001F9D00(self + 0xC0),
                                func_0016F6D0(func_001F93C0(func_001F9C80(self + 0xC0)), (f32)j * *(f32*)(self + 0x1A0)));
            func_004C96F0(self, &e);
            char* p;
            if ((p = (char*)func_000D6BD0(0x1B0)) != 0) {
                GimRing_Construct2(p, &e, 0);
                *(void**)(p + 0x1C) = D_0085C210;
                *(void**)(p + 0x48) = D_0085C240;
            }
            *slot = p;
        }
    }
}
}
