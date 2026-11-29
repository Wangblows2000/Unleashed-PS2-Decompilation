#include "common.h"
struct T16 { char pad[0x10]; };
struct CC_001FE7A0 : T16 { CC_001FE7A0(int, int); };
struct CC_001FEB90 : T16 { CC_001FEB90(int, int, int, int); };
struct CC_001FEA90 : T16 { CC_001FEA90(int, int, int); };
struct CC_001FE9D0 : T16 { CC_001FE9D0(int, int); };
struct CC_001FE690 : T16 { CC_001FE690(); };
extern "C" void* D_00872FAC;
extern "C" void* func_001FEF90(void*, const T16&, const T16&);
extern "C" void* func_001FEE70(const T16&, const T16&);
extern "C" void* func_00248930(void* s, int mode) {
    void* r;
    switch (mode) {
    case 0:
    default:
        r = func_001FEF90(D_00872FAC, CC_001FE7A0(0x26, 0x10), CC_001FEB90(0x23, 0x12, 0x25, 8));
        break;
    case 1:
        r = func_001FEE70(CC_001FE7A0(0x26, 0x10), CC_001FEB90(0x23, 0x12, 0x25, 8));
        break;
    case 2:
        r = func_001FEF90(D_00872FAC, CC_001FE7A0(0x26, 0x10), CC_001FEA90(0x23, 0x12, 8));
        break;
    case 3:
        r = func_001FEF90(D_00872FAC, CC_001FE7A0(0x26, 0x10), CC_001FE9D0(0x12, 8));
        break;
    }
    return func_001FEF90(r, CC_001FE690(), CC_001FE9D0(9, 10));
}
