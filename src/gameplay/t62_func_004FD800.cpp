#include "common.h"
struct T62Sub4FD { char pad[0x24]; s32 f24; };
struct T62Ent4FD { T62Sub4FD sub[7]; char pad[0x124 - 0x118]; };
struct T62S4FD {
    char pad0[0x18]; s32 i18; char pad1c[4]; T62Ent4FD e[4];
    void func_004FD800(s32* p);
};
extern "C" void* func_004F73E0();
extern "C" s32 func_004F7930(void* m);
extern "C" void func_004FE090(T62S4FD* s);
void T62S4FD::func_004FD800(s32* p) {
    func_004F7930(func_004F73E0());
    if (*p != 0) {
        func_004FE090(this);
        return;
    }
    T62Ent4FD* e = &this->e[func_004F7930(func_004F73E0())];
    int j = i18 * 0x28; *(s32*)((int)e + j + 0x24) = 13;
}
