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
class boost_detail_sp_counted_base { public: long use; long weak; boost_detail_sp_counted_base() { use = 1; weak = 1; } virtual ~boost_detail_sp_counted_base() {} };
class boost_detail_sp_counted_impl_p_CNutsFireChargePosition : public boost_detail_sp_counted_base { public: C_00869520* p; boost_detail_sp_counted_impl_p_CNutsFireChargePosition(C_00869520* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_CNutsFireChargePosition() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() { func_000D15C0(this); } };
class CC_002EF8C0 {
public:
    C_00869520* p;
    boost_detail_sp_counted_base* c;
    CC_002EF8C0(C_00869520* q);
};
CC_002EF8C0::CC_002EF8C0(C_00869520* q) {
    p = q;
    c = 0;
    c = new boost_detail_sp_counted_impl_p_CNutsFireChargePosition(q);
    if (!c) {
        delete q;
        std_bad_alloc e;
    }
    func_000E9D30(&c, q, q);
}
