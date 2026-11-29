#include "common.h"
// Selects a pointer from one of several tables by type bits of id, then calls func_00537CF0(D_00873F48, ptr).
extern "C" void* D_00873F48;
extern "C" void* D_0076C0E0[];
extern "C" void* D_0076BF80[];
extern "C" void* D_0076BD80[];
extern "C" void* D_0076C240[];
extern "C" void* D_0076BC80[];
extern "C" void* D_0076C340[];
extern "C" void* D_0076BE80[];
extern "C" void* D_0076C4C0[];
extern "C" void* D_0076C480[];
extern "C" void* D_0076C440[];
extern "C" void* D_0076C540[];
extern "C" void* D_0076C500[];
extern "C" void func_00537CF0(void* a, void* b);
extern "C" void func_00536110(u32 id) {
    u32 i = id & 0xFFF;
    void* p;
    if (id & 0x80000000) {
        if (id & 0x100000) p = D_0076C0E0[i];
        else p = D_0076BF80[i];
    } else {
        switch (id & 0xF0000) {
        default:
            if ((id & 0xF000) != 0x1000) {
                if (id & 0x100000) p = D_0076C240[i];
                else p = D_0076BC80[i];
            } else p = D_0076BD80[i];
            break;
        case 0x10000:
            if (id & 0x100000) p = D_0076C340[i];
            else p = D_0076BE80[i];
            break;
        case 0x40000:
            if ((id & 0xF000) != 0x1000) {
                if (id & 0x100000) p = D_0076C480[i];
                else p = D_0076C440[i];
            } else p = D_0076C4C0[i];
            break;
        case 0x50000:
            if (id & 0x100000) p = D_0076C540[i];
            else p = D_0076C500[i];
            break;
        }
    }
    func_00537CF0(D_00873F48, p);
}
