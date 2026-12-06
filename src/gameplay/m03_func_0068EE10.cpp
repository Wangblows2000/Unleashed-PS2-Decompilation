#include "common.h"
extern "C" char* D_00872C08;
extern "C" char D_00872C04;
extern "C" char D_00874500[];
extern "C" char D_008B4050[];
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void* func_000D6BD0(u32 n);
struct NB68 { static void* operator new(unsigned int n) { return func_000D6BD0(n); } };
class CC_CChangeProgressive : public NB68 { public: char pad[0x98]; CC_CChangeProgressive(); };
class CC_CChangePAL_NTSC : public NB68 { public: char pad[0x98]; CC_CChangePAL_NTSC(); };
inline char* inst() {
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_008B4050);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
extern "C" void* func_0068EE10() {
    switch (*(s8*)(inst() + 5)) {
    case 1:
        return new CC_CChangeProgressive;
    case 2:
        return new CC_CChangePAL_NTSC;
    }
    return 0;
}
