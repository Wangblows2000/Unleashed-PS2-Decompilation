#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" char* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" s32 func_00943280(char* p, s32 a, s32 b, s32 c);
extern "C" void func_009431F0(char* p, s32 id, s32 fl, s32 a, s32 b, f32 k);
extern "C" void EnmEggTyphoonNight_CStateCatched_vfunc05_ENM_NIGH() {
    s32 id;
    s32 fl;
    f32 k;
    char* s = func_00164070();
    func_008D0250(s + 0xA90, D_007C2DD0);
    id = -1;
    k = 0.2f;
    fl = 0;
    switch (*(s32*)(s + 0xBE4)) {
    case 0: id = 2; break;
    case 1: id = 2; break;
    case 2: id = 10; break;
    case 3: id = 0x1B; fl = 1; break;
    case 4: k = 1.0f; id = 0x16; break;
    case 5: id = 0x14; break;
    case 6: id = 0x15; break;
    case 7: id = 1; break;
    case 8: id = 0xE; break;
    case 9: id = 0xF; fl = 1; break;
    case 10: id = 0x10; func_00943280(s, 0xA3EAE, 0, -1); break;
    }
    if (id != -1) func_009431F0(s, id, fl, 0, 0, k);
}
