#include "common.h"
struct Clk { u8 stat; u8 second; u8 minute; u8 hour; u8 pad; u8 day; u8 month; u8 year; };
extern "C" {
long func_0068A3B8();
s32 func_00671368(Clk* c);
void func_0068A170(u64 t, u32* sec, u32* usec);
void func_0068E1D0(Clk* c);
}
inline u8 Bcd(u8 b) {
    u8 r = 0;
    r += b & 0xF;
    r += (u8)(((b >> 4) & 0xF) * 10);
    return r;
}
extern "C" s32 func_000E3210(s32* p) {
    if (p) {
        s32 tries = 0;
        Clk clk;
        s32 r;
        for (;;) {
            int start = func_0068A3B8();
            r = func_00671368(&clk);
            if (r == 1 && clk.stat == 0) break;
            tries++;
            if (tries >= 4) break;
            u32 sec, usec;
            do {
                func_0068A170((u32)((int)func_0068A3B8() - start), &sec, &usec);
                usec = usec + sec * 1000000;
            } while (usec / 1000 < 300);
        }
        func_0068E1D0(&clk);
        p[0] = Bcd(clk.second);
        p[1] = Bcd(clk.minute);
        p[2] = Bcd(clk.hour);
        p[3] = Bcd(clk.day);
        p[4] = Bcd(clk.month);
        p[5] = Bcd(clk.year) + 2000;
        p[6] = 0;
        p[7] = 0;
        p[8] = 0;
        p[9] = 0;
        if (r == 1 && clk.stat == 0) return 1;
    }
    return 0;
}
