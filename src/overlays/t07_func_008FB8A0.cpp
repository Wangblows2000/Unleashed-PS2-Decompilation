#include "common.h"
struct CO_008D36D0_008D3660 {
    char pad[0x10];
    CO_008D36D0_008D3660(void* s);
    ~CO_008D36D0_008D3660();
};
extern "C" void* func_00164120(void* p);
extern "C" s32 func_008D33A0(CO_008D36D0_008D3660* s, void* k);
extern "C" void func_00278A50(void* self);
extern "C" void* D_0093FB20[];
extern "C" void* D_0093FAB8[];
extern "C" s32 func_008FB8A0(u8* self) {
    if (*(s32*)(self + 0xAB8)) return 0;
    {
        CO_008D36D0_008D3660 s(func_00164120(self + 0xC38));
        if (func_008D33A0(&s, D_0093FB20[0]) && func_008D33A0(&s, D_0093FAB8[0])) {
            func_00278A50(self);
        }
    }
    return 0;
}
