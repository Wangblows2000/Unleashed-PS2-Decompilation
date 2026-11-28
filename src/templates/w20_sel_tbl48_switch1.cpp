// Family template: switch (D_A0[0]) { case N0: return D_A1 + 48; default: return D_A1; }
// SYMBOL: func_@SELF@
#include "common.h"
extern int D_@A0@[];
extern u8 D_@A1@[];
extern "C" u8* func_@SELF@() {
    switch (D_@A0@[0]) { case @N0@: return D_@A1@ + 48; default: return D_@A1@; }
}
