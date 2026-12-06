#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_004022D0(void*, int);
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_000DB420(void*, const CVector&);
extern "C" int func_001EDFD0(int);
extern "C" int D_00872F48;
extern "C" int func_004027D0(char* s, char* o) {
    *(int*)(o + 0x10) = func_004022D0(s, *(u8*)(s + 0x220));
    func_000DB420(o + 0x20, func_001F9D00(s + 0xC0));
    *(f32*)(o + 0x30) = *(f32*)(s + 0x1B4) + *(f32*)(s + 0x1B0);
    *(f32*)(o + 0x34) = *(f32*)(s + 0x1B0);
    *(int*)(o + 0x38) = *(int*)(s + 0x1B8);
    *(int*)(o + 0x3C) = *(int*)(s + 0x1BC) ? func_001EDFD0(D_00872F48) : 0;
    return 1;
}
