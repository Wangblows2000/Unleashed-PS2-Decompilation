#include "common.h"
struct P8D78C0 {
    void func_008D7850();
    void func_008D7A30();
    void func_008D87F0();
    void func_008D8A80();
    void func_008D94E0();
    void func_008D9810();
    void func_008D9BE0();
};
extern "C" void func_008D78C0(P8D78C0* self) {
    if (*(s32*)((u8*)self + 0xA1C) != 0) {
        void (P8D78C0::*tbl[7])() = {
            &P8D78C0::func_008D7850, &P8D78C0::func_008D7A30, &P8D78C0::func_008D87F0, &P8D78C0::func_008D8A80,
            &P8D78C0::func_008D94E0, &P8D78C0::func_008D9810, &P8D78C0::func_008D9BE0 };
        *(s32*)((u8*)self + 0xA40) = *(s32*)((u8*)self + 0xA3C);
        *(s32*)((u8*)self + 0xA3C) = 1;
        *(s32*)((u8*)self + 0xA38) = 0;
        (self->*tbl[*(s32*)((u8*)self + 0xA3C)])();
    }
}
