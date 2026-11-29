#include "common.h"
struct It2D3CC0 { char* p; };
typedef u16 Fl2D3CC0;
struct Ios2D3CC0 { char pad[0x38]; Fl2D3CC0 fl; Fl2D3CC0 flags() const { return *(volatile Fl2D3CC0*)&fl; } };
extern "C" char* func_002D4230(Ios2D3CC0& ios, long v, char* buf);
extern "C" It2D3CC0 func_002D3ED0(It2D3CC0 it, Ios2D3CC0& ios, char fill, char* pre, s32 n, char* buf, char* end);
extern "C" It2D3CC0 func_002D3CC0(It2D3CC0 it, Ios2D3CC0& ios, char fill, long v) {
    char buf[0x30];
    s32 n = 0;
    if (v >= 0 && (Fl2D3CC0)(ios.flags() & 0x800)) {
        buf[0x2F] = '+';
        n = 1;
    } else if (v < 0) {
        buf[0x2F] = '-';
        n = 1;
        v = -v;
    }
    return func_002D3ED0(it, ios, fill, &buf[0x2F], n, buf, func_002D4230(ios, v, buf));
}
