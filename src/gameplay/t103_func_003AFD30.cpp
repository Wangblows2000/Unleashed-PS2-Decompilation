#include "common.h"
struct B24 { s32 v[6]; };
struct B8 { s32 v[2]; };
struct Nc4 { s32 v; Nc4(const Nc4& o) {} };
struct Nc8 { s32 v[2]; Nc8(const Nc8& o) {} };
struct Info {
    s32 mode; Nc4 h4; B24 b8; s32 b20; s32 b24; Nc8 h28; s32 n30; Nc4 h34;
};
struct L { s32 hdr[2]; Info info; L(const Info& i) : info(i) {} ~L() {} };
extern "C" const Info D_0087F840;
extern "C" char D_0087F7B0[];
extern "C" void* D_00872F48;
extern "C" char D_007F0790[], D_007F07A0[], D_007F04F8[], D_007F07D8[];
extern "C" s32 func_0010D340(void* p);
extern "C" s32 func_001ED7D0(void* o, s32 a, s32 b);
extern "C" void func_003AEBC0(void* s, const char* n);
extern "C" void func_003AFBA0(void* s);
extern "C" void func_003AFD30(void* s) {
    if (func_0010D340(D_0087F7B0)) {
        if (func_001ED7D0(D_00872F48, 0, 0) == 0) {
            L l(D_0087F840);
            switch (l.info.mode) {
            case 0:
                func_003AEBC0(s, D_007F0790);
                break;
            case 0x79:
            case 0x7B:
                func_003AEBC0(s, D_007F07A0);
                break;
            }
        } else {
            L l(D_0087F840);
            switch (l.info.mode) {
            case 100:
                func_003AEBC0(s, D_007F07D8);
                break;
            case 0x67:
                func_003AEBC0(s, D_007F04F8);
                break;
            }
        }
        func_003AFBA0(s);
    }
}
