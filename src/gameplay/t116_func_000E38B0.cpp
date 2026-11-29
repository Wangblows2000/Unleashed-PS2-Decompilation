#include "common.h"
extern "C" void func_00539F80(void*, void (*)(), void*);
struct O8 { int a, b; };
extern "C" void func_000E3AF0(void*);
extern "C" void func_000E3860();
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0();
extern "C" void func_000E3B40(void*);
extern "C" void func_000E3B50(void*);
extern "C" void func_000E3B20(void*);
extern "C" void func_000E3B30(void*);
extern "C" void func_000D0320(void*, int, int);
extern "C" s8 D_00872CCC;
extern "C" O8* D_00872CC8;
extern "C" O8 D_00872CD0;
extern "C" char D_0087C340[];
extern "C" s8 D_00872C04;
extern "C" char* D_00872C08;
extern "C" char D_00874500[];
extern "C" char D_0087C350[];
static inline O8* instA() {
    if (D_00872CC8 == 0) {
        if (!D_00872CCC) {
            func_000E3AF0(&D_00872CD0);
            func_00539F80(&D_00872CD0, func_000E3860, D_0087C340);
            D_00872CCC = 1;
        }
        D_00872CC8 = &D_00872CD0;
    }
    return D_00872CC8;
}
static inline char* instB() {
    if (D_00872C08 == 0) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_0087C350);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
extern "C" void func_000E38B0(void* self, int on) {
    if (on) {
        func_000E3B40(instA());
        func_000E3B50(instA());
        func_000D0320(instB(), 8, 1);
    } else {
        func_000E3B20(instA());
        func_000E3B30(instA());
        func_000D0320(instB(), 8, 0);
    }
}
