#include "common.h"
class PathAnimation_Animation {
public:
    PathAnimation_Animation() {}
    virtual ~PathAnimation_Animation();
};
class KeyframedPath : public PathAnimation_Animation {
public:
    s32 m4, m8, mC, m10, m14, m18;
    char pad[0x60 - 0x1C];
    KeyframedPath() : m4(0), m8(1), mC(0), m10(0), m14(0), m18(0) {}
};
class boost_detail_sp_counted_base {
public:
    s64 use;
    s64 weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
};
class boost_detail_sp_counted_impl_p_KeyframedPath : public boost_detail_sp_counted_base {
public:
    KeyframedPath* px;
    boost_detail_sp_counted_impl_p_KeyframedPath(KeyframedPath* p) : px(p) {}
};
class std_exception {
public:
    virtual ~std_exception() {}
};
class std_bad_alloc : public std_exception {
public:
    std_bad_alloc() {}
    virtual ~std_bad_alloc() {}
};
extern "C" void func_000D15C0(std_bad_alloc*);
struct SC {
    boost_detail_sp_counted_base* pi;
    SC() : pi(0) {}
    SC(KeyframedPath* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_KeyframedPath(p);
        if (pi == 0) {
            delete p;
            std_bad_alloc e;
            func_000D15C0(&e);
        }
    }
};
extern "C" void func_000E9D30(SC*, void*, void*);
struct SP {
    KeyframedPath* px;
    SC pn;
    SP() : px(0) {}
    SP(KeyframedPath* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct AP {
    KeyframedPath* p;
    AP(KeyframedPath* x) : p(x) {}
    ~AP() { delete p; }
    KeyframedPath* get() { return p; }
    KeyframedPath* release() { KeyframedPath* t = p; p = 0; return t; }
};
struct Info { char pad[8]; s32 type; };
struct IP { Info* px; };
extern "C" s32 func_00228040(KeyframedPath*, IP*, void*, void*, void*);
extern "C" s32 func_00227E20(KeyframedPath*, IP*, void*, void*, void*);
extern "C" SP func_00227AC0(void* self, IP* info, void* a, void* b, void* c) {
    s32 type = info->px->type;
    if (type == 0) return SP();
    AP ap(new KeyframedPath);
    if (!ap.get()) return SP();
    if (type == 2) {
        if (!(u8)func_00228040(ap.get(), info, a, b, c)) return SP();
    } else {
        if (!(u8)func_00227E20(ap.get(), info, a, b, c)) return SP();
    }
    return SP(ap.release());
}
