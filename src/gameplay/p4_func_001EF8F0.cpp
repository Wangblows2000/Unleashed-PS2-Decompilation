#include "common.h"
class UnkVirt_001EF8F0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~UnkVirt_001EF8F0();
};
struct H_1EF8F0 { char pad0[6]; s16 n; };
struct O_1EF8F0 {
    void* vt;
    void* p4;
    char pad8[0x20 - 8];
    H_1EF8F0* p20;
    char pad24[4];
    UnkVirt_001EF8F0* p28;
};
extern "C" u8 D_0084F140[];
extern "C" void func_001F25C0(void*, O_1EF8F0*);
extern "C" void func_005F4410(H_1EF8F0*);
extern "C" void func_005F4340(H_1EF8F0*);
extern "C" void func_00201B80(O_1EF8F0*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" O_1EF8F0* CEntityUnit_Destruct(O_1EF8F0* o, s16 flag) {
    if (o) {
        o->vt = D_0084F140;
        if (o->p4) func_001F25C0(o->p4, o);
        if (o->p20) {
            if (o->p20->n > 0) {
                func_005F4410(o->p20);
                func_005F4340(o->p20);
            }
        }
        if (o->p28) {
            delete o->p28;
            o->p28 = 0;
        }
        func_00201B80(o, 0);
        if (flag > 0) func_000D6BF0(o);
    }
    return o;
}
/* CEntityUnit_Destruct was func_001EF8F0 (address 0x001EF8F0); evidence: analysis/naming/names.csv */
