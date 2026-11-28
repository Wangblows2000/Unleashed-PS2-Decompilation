/*
 * func_00126930 -- SLUS_218.46, 0x00126930, 48 bytes. Names are placeholders.
 * Packs its arguments into a local 8-byte record {u32 w; u8 b0..b3} and calls
 * func_00138220(self, &record).
 * TENTATIVE: parameter types and names; record layout.
 */
#include "common.h"
struct H5Rec126930 {
    u32 w;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
};
extern "C" void func_00138220(void* self, H5Rec126930* p);
extern "C" void func_00126930(void* self, u8 a1, u8 a2, u32 a3, u8 a4, u8 a5) {
    H5Rec126930 s;
    s.b0 = a1;
    s.b1 = a2;
    s.w = a3;
    s.b2 = a4;
    s.b3 = a5;
    func_00138220(self, &s);
}
