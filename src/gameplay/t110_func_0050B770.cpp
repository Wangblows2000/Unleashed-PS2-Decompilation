#include "common.h"
struct S { u8 pad[0x94]; u8 b94; };
extern "C" s32 func_00680488();
extern "C" s32 func_00515530(S*);
extern "C" void func_00515730(S*);
extern "C" void func_0050B490(S*);
extern "C" void func_0050B960(S*);
extern "C" void func_0050BC10(S*);
extern "C" void func_0050BC50(S*);
extern "C" void func_0050BCD0(S*);
extern "C" void func_0050BD20(S*);
extern "C" void func_0050BD70(S*);
extern "C" void func_0050BDC0(S*);
extern "C" void func_0050BE30(S*);
extern "C" void func_0050C590(S*);
extern "C" void func_0050CA80(S*);
extern "C" void func_0050CB80(S*);
extern "C" void func_0050D960(S*);
extern "C" void func_0050DC90(S*);
extern "C" void func_0050DFD0(S*);
extern "C" void func_0050E390(S*);
extern "C" void func_0050E560(S*);
extern "C" void func_0050B770(S* s) {
    func_00680488();
    if (func_00515530(s)) func_00515730(s);
    switch (s->b94) {
    case 1: func_0050B960(s); break;
    case 2: func_0050BC10(s); break;
    case 3: func_0050BC50(s); break;
    case 4: func_0050BC50(s); break;
    case 5: func_0050BCD0(s); break;
    case 6: func_0050BD20(s); break;
    case 7: func_0050BD70(s); break;
    case 8: func_0050BDC0(s); break;
    case 9: func_0050BCD0(s); break;
    case 10: func_0050BD20(s); break;
    case 11: func_0050BE30(s); break;
    case 12: func_0050C590(s); break;
    case 13: func_0050CA80(s); break;
    case 14: func_0050CB80(s); break;
    case 15: func_0050CB80(s); break;
    case 16: func_0050D960(s); break;
    case 17: func_0050DC90(s); break;
    case 18: func_0050DC90(s); break;
    case 19: func_0050DC90(s); break;
    case 20: func_0050DFD0(s); break;
    case 21: func_0050DFD0(s); break;
    case 22: func_0050DFD0(s); break;
    case 23: func_0050E390(s); break;
    case 24: func_0050E560(s); break;
    case 25: func_0050B490(s); break;
    }
}
