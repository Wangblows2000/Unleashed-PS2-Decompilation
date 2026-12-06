#include "common.h"
class UnkVirt_00144500 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(void* c);
    char pad[0x20];
    u32 n;
};
struct O8 { s32 a, b; };
struct SQI;
extern "C" void func_00149B80(O8* o, void* c);
extern "C" void func_00149E70(void* c, SQI* s);
extern "C" void func_00149EA0(void* l, SQI* s);
struct SQI {
    char p0[4];
    u32 flags;
    char p8[0xC];
    char* x14;
    char p18[4];
    UnkVirt_00144500* cls;
    char p20[0xC];
    O8 vals[1];
    void Mark(void* c) {
        if (!(flags & 0x80000000)) {
            flags |= 0x80000000;
            cls->v2(c);
            u32 n = cls->n;
            for (u32 i = 0; i < n; i++) {
                func_00149B80(&vals[i], c);
            }
            func_00149EA0(x14 + 0x3C, this);
            func_00149E70(c, this);
        }
    }
};
extern "C" void SQInstance_vfunc02(SQI* s, void* c) {
    s->Mark(c);
}
/* SQInstance_vfunc02 was func_00144500 (address 0x00144500); evidence: analysis/naming/names.csv */
