#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
struct M8 { char pad[0xC]; };
extern "C" void func_002292E0(M8* m, void* const& o);
extern "C" u8 D_00850528[];
struct TR { void* vt; s32 x4; M8 m8; s32 x14, x18, x1C, x20; };
static inline void* id(TR* p) { return p; }
class KeyframedPathScene {
public:
    virtual ~KeyframedPathScene();
    s32 x4;
    M8 m8;
    s32 x14, x18, x1C, x20;
};
typedef KeyframedPathScene T;
class boost_detail_sp_counted_base {
public:
    s64 use_count_;
    s64 weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base();
    virtual void dispose() = 0;
    virtual void destroy();
};
class boost_detail_sp_counted_impl_p_KeyframedPathScene : public boost_detail_sp_counted_base {
public:
    T* px_;
    boost_detail_sp_counted_impl_p_KeyframedPathScene(T* p) : px_(p) {}
    virtual void dispose();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, T* a, T* b);
struct Cnt {
    boost_detail_sp_counted_base* pi_;
    Cnt() : pi_(0) {}
    Cnt(T* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_KeyframedPathScene(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct SPT {
    T* px;
    Cnt pn;
    SPT() : px(0), pn() {}
    SPT(T* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct AP {
    T* p;
    AP(T* q) : p(q) {}
    ~AP() { delete p; }
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* release() { T* t = p; p = 0; return t; }
};
static inline TR* make() {
    TR* raw;
    if ((raw = (TR*)func_000D6BD0(0x24)) != 0) {
        void* const& h = id(raw);
        raw->vt = D_00850528;
        raw->x4 = 0;
        func_002292E0(&raw->m8, h);
        raw->x14 = 0;
        raw->x18 = 0;
        raw->x1C = 0;
        raw->x20 = 0;
    }
    return raw;
}
struct X { s32 x0; char x4[4]; };
extern "C" s32 func_00228680(T* p, void* a);
extern "C" void func_00229440(void* a, void* b);
extern "C" SPT KeyframedPathScene_MakeSharedPtr(X* x, void* a) {
    AP ap((T*)make());
    if (!ap.get()) return SPT();
    if (!func_00228680(ap.get(), a)) return SPT();
    func_00229440(x->x4, &ap->m8);
    ap->x4 = (s32)x;
    return SPT(ap.release());
}
/* KeyframedPathScene_MakeSharedPtr was func_00228F90 (address 0x00228F90); evidence: analysis/naming/names.csv */
