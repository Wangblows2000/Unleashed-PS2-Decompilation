#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void func_000D15C0(void* e);
extern "C" void func_000E9D30(void* pn, void* a, void* b);
class CC_PathAnimation_Entity {
public:
    virtual ~CC_PathAnimation_Entity();
    CC_PathAnimation_Entity(const struct E8& a);
    char pad[0x14];
};
class boost_detail_sp_counted_base {
public:
    long use_count;
    long weak_count;
    boost_detail_sp_counted_base() : use_count(1), weak_count(1) {}
    virtual ~boost_detail_sp_counted_base();
    virtual void dispose() = 0;
};
class boost_detail_sp_counted_impl_p_PathAnimation_Entity : public boost_detail_sp_counted_base {
public:
    CC_PathAnimation_Entity* px;
    boost_detail_sp_counted_impl_p_PathAnimation_Entity(CC_PathAnimation_Entity* p) : px(p) {}
    virtual ~boost_detail_sp_counted_impl_p_PathAnimation_Entity();
    virtual void dispose();
};
class std_exception {
public:
    std_exception() {}
    virtual ~std_exception() {}
};
class std_bad_alloc : public std_exception {
public:
    std_bad_alloc() {}
    virtual ~std_bad_alloc() {}
};
inline void checked_delete(CC_PathAnimation_Entity* p) { delete p; }
struct Count {
    boost_detail_sp_counted_base* pi;
    Count() : pi(0) {}
    Count(CC_PathAnimation_Entity* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_PathAnimation_Entity(p);
        if (pi == 0) {
            checked_delete(p);
            std_bad_alloc e;
            func_000D15C0(&e);
        }
    }
};
struct SP {
    CC_PathAnimation_Entity* px;
    Count pn;
    SP() : px(0), pn() {}
    SP(CC_PathAnimation_Entity* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct E8 { s32 a, b; };
struct Src { char pad[0x20]; E8* arr; };
extern "C" SP func_00228CF0(Src* s, int idx) {
    if (idx != -1) return SP(new CC_PathAnimation_Entity(s->arr[idx]));
    return SP();
}
