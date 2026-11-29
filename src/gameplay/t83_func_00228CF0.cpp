#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void func_000D15C0(void* e);
extern "C" void func_000E9D30(void* pn, void* a, void* b);
class CC_00229F40 {
public:
    virtual ~CC_00229F40();
    CC_00229F40(const struct E8& a);
    char pad[0x14];
};
class C_0084A720 {
public:
    long use_count;
    long weak_count;
    C_0084A720() : use_count(1), weak_count(1) {}
    virtual ~C_0084A720();
    virtual void dispose() = 0;
};
class C_00850510 : public C_0084A720 {
public:
    CC_00229F40* px;
    C_00850510(CC_00229F40* p) : px(p) {}
    virtual ~C_00850510();
    virtual void dispose();
};
class C_0084A6A0 {
public:
    C_0084A6A0() {}
    virtual ~C_0084A6A0() {}
};
class C_0084A6B0 : public C_0084A6A0 {
public:
    C_0084A6B0() {}
    virtual ~C_0084A6B0() {}
};
inline void checked_delete(CC_00229F40* p) { delete p; }
struct Count {
    C_0084A720* pi;
    Count() : pi(0) {}
    Count(CC_00229F40* p) : pi(0) {
        pi = new C_00850510(p);
        if (pi == 0) {
            checked_delete(p);
            C_0084A6B0 e;
            func_000D15C0(&e);
        }
    }
};
struct SP {
    CC_00229F40* px;
    Count pn;
    SP() : px(0), pn() {}
    SP(CC_00229F40* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct E8 { s32 a, b; };
struct Src { char pad[0x20]; E8* arr; };
extern "C" SP func_00228CF0(Src* s, int idx) {
    if (idx != -1) return SP(new CC_00229F40(s->arr[idx]));
    return SP();
}
