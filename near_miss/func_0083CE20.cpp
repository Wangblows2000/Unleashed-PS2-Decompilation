// near miss: 8/30, placement new adds null check; vptr/m814 should use absolute addressing
#include "common.h"
extern "C" {
extern u8 D_008578E8[];
extern char D_00891648[];
void func_002A34D0(void*);
void func_000FD090(void*);
void func_0067ECC8(void*, s32, u32);
void func_00539F80(void*, void*, void*);
void func_003FBD00(void);
}
inline void* operator new(unsigned int, void* p) { return p; }
struct B { char pad[8]; void* vp; B() { func_002A34D0(this); vp = D_008578E8; } };
struct M { char pad[4]; M() { func_000FD090(this); } };
struct O : B { char mC[0x800]; s32 m80C; s16 m810; char pad812[2]; M m814;
    O() { m80C = 0; m810 = 0; func_0067ECC8(mC, 0, 0x800); } };
extern "C" char D_00891660[];
extern "C" void func_0083CE20(void) {
    new (D_00891660) O;
    func_00539F80(D_00891660, (void*)func_003FBD00, D_00891648);
}
