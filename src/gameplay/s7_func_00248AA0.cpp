#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(char*, int);
extern "C" void Vec3_Normalize(char*);
extern "C" void func_00248AA0(char* self, int a, int b) {
    func_000DB420(self + 0x470, a);
    if (b) Vec3_Normalize(self + 0x470);
    *(u8*)(self + 0x388) = 1;
}
