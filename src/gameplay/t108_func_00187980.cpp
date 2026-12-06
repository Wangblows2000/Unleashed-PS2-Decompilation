#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_001788D0(void*, int);
extern "C" void func_001F94C0(void*);
extern "C" f32 func_001F93B0(const void*);
extern "C" CVector func_001835D0(void*);
extern "C" CVector func_0016FF70(const CVector&);
extern "C" CVector func_00183720(void*);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" f32 func_0018B320(void*);
extern "C" CVector func_000DB420(void*, const CVector&);
extern "C" CVector func_000ED300(void*, void*);
extern "C" f32 func_001F9300(const CVector&, const CVector&);
extern "C" void func_00187980(char* self) {
    if (func_001788D0(*(void**)(self + 0x37C), 0x11)) {
        func_001F94C0(self + 0x230);
    } else if (*(u8*)(self + 0x284) != 0 || func_001788D0(*(void**)(self + 0x37C), 0x10)) {
        func_000DB420(self + 0x230, func_0016F6D0(
            func_0016F6D0(func_0016FF70(func_001835D0(self)), func_001F93B0(&func_00183720(self))), func_0018B320(self)));
    } else if (func_001F93B0(self + 0x230) > 0.0001f) {
        func_000DB420(self + 0x230, func_0016F6D0(
            func_0016F6D0(func_0016FF70(func_001835D0(self)), func_001F93B0(&func_00183720(self))), func_0018B320(self)));
    }
    if (*(u8*)(self + 0x284) != 0) {
        CVector d = func_000ED300(self + 0x640, self + 0x230);
        *(f32*)(self + 0x4F4) = func_001F9300(d, func_0016FF70(func_001835D0(self)));
    } else {
        *(f32*)(self + 0x4F4) = 0.0f;
    }
}
