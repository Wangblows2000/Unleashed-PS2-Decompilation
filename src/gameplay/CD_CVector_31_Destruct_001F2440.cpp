#include "common.h"
extern "C" void func_0064CB60(void* p);
extern "C" void func_0054A410(void* p);
extern "C" void func_0064C8B0(void* p, int f);
extern "C" void func_000D6BF0(void* p);
class Obj {
public:
    virtual ~Obj();
    u16 flag;
    s16 cnt;
    char pad[0x54 - 8];
    char* f54;
    char pad2[0x98 - 0x58];
    char f98[4];
};
struct Ref {
    Obj* p;
    void reset() {
        Obj* q = p;
        if (q) {
            if (q->flag) {
                if (--q->cnt == 0) delete q;
            }
            p = 0;
        }
    }
    ~Ref() { reset(); }
};
struct OwnB {
    void* p;
    ~OwnB() { func_0064C8B0(p, 1); }
};
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class CD_CVector_31 {
public:
    Ref a;
    OwnB b;
    char pad[8];
    CVector v;
    ~CD_CVector_31();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CD_CVector_31::~CD_CVector_31() {
        if (b.p) func_0064CB60(b.p);
        Obj* o = a.p;
        func_0054A410(o->f98);
        func_0054A410(o->f54 + 8);
        a.reset();
}
