#include "common.h"
class UnkVirt_00149CF0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    s32 rc;
    s32 f8;
    UnkVirt_00149CF0* next;
};
class UnkVirtB_00149CF0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(UnkVirt_00149CF0** l);
};
extern "C" void func_0014A0D0(void*, UnkVirt_00149CF0**);
extern "C" void func_00149B80(void*, UnkVirt_00149CF0**);
extern "C" void func_00144850(UnkVirt_00149CF0*);
struct O {
    char pad0[0x3C];
    UnkVirt_00149CF0* f3C;
    char pad40[4];
    UnkVirtB_00149CF0* f44;
};
extern "C" s32 func_00149CF0(O* s) {
    UnkVirt_00149CF0* list = 0;
    s32 n = 0;
    s->f44->v2(&list);
    func_0014A0D0((char*)s + 0x18, &list);
    func_00149B80((char*)s + 0x2C, &list);
    func_00149B80((char*)s + 0x4, &list);
    func_00149B80((char*)s + 0x48, &list);
    func_00149B80((char*)s + 0x50, &list);
    func_00149B80((char*)s + 0x58, &list);
    func_00149B80((char*)s + 0x60, &list);
    func_00149B80((char*)s + 0x68, &list);
    func_00149B80((char*)s + 0x78, &list);
    func_00149B80((char*)s + 0x70, &list);
    func_00149B80((char*)s + 0x80, &list);
    func_00149B80((char*)s + 0x88, &list);
    func_00149B80((char*)s + 0x90, &list);
    UnkVirt_00149CF0* o;
    for (o = s->f3C; o; n++) {
        o->rc++;
        o->v3();
        UnkVirt_00149CF0* nx = o->next;
        if (--o->rc == 0) o->v1();
        o = nx;
    }
    for (o = list; o; o = o->next) func_00144850(o);
    s->f3C = list;
    return n;
}
