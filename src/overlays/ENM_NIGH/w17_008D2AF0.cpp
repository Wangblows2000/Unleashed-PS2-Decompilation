/* w17: ENM_NIGH 0x008D2AF0, 192 bytes. Build a default vector, run a discarded vector helper on it with one of two sources (a helper result with 1.0 when the flag at +0xA13 is set, else the owner at +0xD0), and return a copy of the vector by value; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F94C0(void* v);
extern "C" void func_001F9760(void* v, void* src);
struct C_00866548 {
    f32 x; f32 y; f32 z;
    C_00866548() { func_001F94C0(this); }
    C_00866548(C_00866548& o) { func_001F9760(this, &o); }
    virtual ~C_00866548() {}
};
extern "C" u8* D_00872F48;
extern "C" C_00866548 func_008D0250(void* a, void* b);
extern "C" u8* func_002F8B80(f32 f);
extern "C" C_00866548 func_008D2AF0(u8* arg) {
    C_00866548 v;
    if (*(u8*)(arg + 0xA13)) {
        func_008D0250(&v, func_002F8B80(1.0f));
    } else {
        func_008D0250(&v, D_00872F48 + 0xD0);
    }
    return v;
}
