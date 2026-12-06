#include "common.h"
extern "C" {
void func_00307EC0(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_00307F00();
void func_00307F60(void* out, void* o, void* a);
void func_003DBF70(void* a, void* b, void* c);
void func_00307FF0(void* o);
void SquirrelObject_Destruct(void* p, s32 f);
}
struct G94 { char b[4]; };
extern G94 D_00872D74; extern u8 D_00891470[];
extern void* D_00873314;
extern s8 D_00872D70;
extern "C" void func_003DBEB0(void* self, void* a, void* c) {
    if (!D_00873314) {
        if (!D_00872D70) {
            func_00307EC0(&D_00872D74);
            func_00539F80(&D_00872D74, (void*)func_00307F00, D_00891470);
            D_00872D70 = 1;
        }
        D_00873314 = &D_00872D74;
    }
    char loc[16];
    void* o = D_00873314;
    func_00307F60(loc, o, a);
    func_003DBF70(self, loc, c);
    func_00307FF0(o);
    SquirrelObject_Destruct(loc, -1);
}
