// Family template (TENTATIVE): owner = func_@A0@(state); if !func_@A1@(): switch state->unk60 { case 0:
// func_@A2@(owner, D_@A3@[0]); case 1: nothing }. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern u32 D_@A3@[4];
u8* func_@A0@(void* state);
s32 func_@A1@();
void func_@A2@(void* owner, u32 desc);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    if (!func_@A1@()) {
        switch (*(s32*)(state + 0x60)) {
        case 0:
            func_@A2@(o, D_@A3@[0]);
            break;
        case 1:
            break;
        }
    }
}
