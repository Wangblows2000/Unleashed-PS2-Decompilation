#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D6BF0(void*);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
struct CD_000DB3D0 { char pad[0x10]; ~CD_000DB3D0(); };
class CD_002A34F0 { public: char pad[8]; virtual void v0(); ~CD_002A34F0(); };
class C_00869520 : public CD_002A34F0 {
public:
    char pad2[4];
    CD_000DB3D0 arr[3];
    ~C_00869520() {}
    void operator delete(void* p) { func_000D6BF0(p); }
};
class C_0084A720 { public: long use; long weak; C_0084A720() { use = 1; weak = 1; } virtual ~C_0084A720() {} };
class C_008538A0 : public C_0084A720 { public: C_00869520* p; C_008538A0(C_00869520* q) { p = q; } virtual ~C_008538A0() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() { func_000D15C0(this); } };
class CC_002EF8C0 {
public:
    C_00869520* p;
    C_0084A720* c;
    CC_002EF8C0(C_00869520* q);
};
CC_002EF8C0::CC_002EF8C0(C_00869520* q) {
    p = q;
    c = 0;
    c = new C_008538A0(q);
    if (!c) {
        delete q;
        C_0084A6B0 e;
    }
    func_000E9D30(&c, q, q);
}
