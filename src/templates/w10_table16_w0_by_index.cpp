// Family template: returns D_@A0@[i].w0 (16-byte-stride table). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W10Tab16i {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wC;
};
extern "C" W10Tab16i D_@A0@[];
extern "C" u32 func_@SELF@(s32 i) {
    return D_@A0@[i].w0;
}
