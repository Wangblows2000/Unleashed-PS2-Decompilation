#include "common.h"
struct It2D3BF0 { char* p; };
typedef u16 Fl2D3BF0;
struct Ios2D3BF0 { char pad[0x38]; Fl2D3BF0 fl; Fl2D3BF0 flags() const { return *(volatile Fl2D3BF0*)&fl; } };
extern "C" char* func_002D4230(Ios2D3BF0& ios, long v, char* buf);
extern "C" It2D3BF0 func_002D3ED0(It2D3BF0 it, Ios2D3BF0& ios, char fill, char* pre, s32 n, char* buf, char* end);
static inline char xch2D3BF0(Ios2D3BF0& ios) { return (Fl2D3BF0)(ios.flags() & 0x4000) ? 'X' : 'x'; }
extern "C" It2D3BF0 func_002D3BF0(It2D3BF0 it, Ios2D3BF0& ios, char fill, long v) {
    char buf[0x30];
    s32 n = 0;
    if ((Fl2D3BF0)(ios.flags() & 0x200)) {
        buf[0x2C] = '0';
        if ((Fl2D3BF0)(ios.flags() & 0x4000)) {
            buf[0x2D] = 'X';
        } else {
            buf[0x2D] = 'x';
        }
        n += 2;
    }
    return func_002D3ED0(it, ios, fill, &buf[0x2C], n, buf, func_002D4230(ios, v, buf));
}
