#include "common.h"
struct T {
    void func_002347F0();
    void func_002349A0();
    void func_00234AB0();
    void func_00234A60();
};
typedef void (T::*PM)();
class C_0084A930 {
public:
    virtual ~C_0084A930();
};
class C_00850C70 : public C_0084A930 {
public:
    PM pm;
    u8 b;
    s32 unk14;
    C_00850C70(PM p) : pm(p), b(1) {}
    virtual ~C_00850C70();
};
class C_00850C60 : public C_0084A930 {
public:
    PM pm;
    u8 b;
    s32 unk14;
    C_00850C60(PM p) : pm(p), b(1) {}
    virtual ~C_00850C60();
};
class C_00850C50 : public C_0084A930 {
public:
    PM pm;
    u8 b;
    s32 unk14;
    C_00850C50(PM p) : pm(p), b(1) {}
    virtual ~C_00850C50();
};
class C_00850C40 : public C_0084A930 {
public:
    PM pm;
    u8 b;
    s32 unk14;
    C_00850C40(PM p) : pm(p), b(1) {}
    virtual ~C_00850C40();
};
struct Name {
    const char* s;
    Name(const char* p) : s(p) {}
};
extern "C" {
extern char D_007B1CD8[];
extern char D_007C6BF8[];
extern char D_007C6DE8[];
extern char D_007C6E28[];
void func_0010C250(void*, Name, C_0084A930*);
}
extern "C" void func_00233E80(void* self, void* r) {
    func_0010C250(r, Name(D_007B1CD8), new C_00850C70(&T::func_002347F0));
    func_0010C250(r, Name(D_007C6BF8), new C_00850C60(&T::func_002349A0));
    func_0010C250(r, Name(D_007C6DE8), new C_00850C50(&T::func_00234AB0));
    func_0010C250(r, Name(D_007C6E28), new C_00850C40(&T::func_00234A60));
}
