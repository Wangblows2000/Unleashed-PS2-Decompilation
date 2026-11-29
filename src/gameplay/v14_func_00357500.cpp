#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned n);
void func_000D6BF0(void* p);
void func_0067D008(int a, void* b);
void func_0067B560();
struct Q { char pad[0xC]; int f; };
extern Q* D_0077F760[];
extern char D_007E98C0[];
extern char D_007D2120[];
}
inline void* operator new(unsigned, void* p) { return p; }
struct Base {
    long use_count_;
    long weak_count_;
    virtual ~Base();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct Cnt {
    Base* pi_;
    Cnt(const Cnt& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~Cnt() { if (pi_ != 0) pi_->release(); }
    Cnt& operator=(const Cnt& r) {
        Base* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
};
struct SP {
    void* px;
    Cnt pn;
};
struct Vec { u32 cap; u32 size; SP* data; };
extern "C" void func_002FC4B0(Vec* v);
static inline const u32& mn(const u32& a, const u32& b) { return (b < a) ? b : a; }
struct Tag {};
static inline void copy_init(Vec* v, SP* d, SP* first, SP* last, Tag) {
    for (; first != last; ++first, ++d) {
        new (d) SP(*first);
        v->size++;
    }
}
extern "C" void func_00357500(Vec* v, SP* first, SP* last) {
    u32 n = last - first;
    if (n <= v->cap) {
        u32 m = mn(n, v->size);
        SP* d = v->data;
        SP* e = d + m;
        for (; d < e; ++d, ++first) *d = *first;
        if (n < v->size) {
            SP* end = v->data + v->size;
            for (; d < end; ++d) d->~SP();
            v->size = n;
        } else if (v->size < n) {
            copy_init(v, d, first, last, Tag());
        }
    } else {
        if (n > 0x1FFFFFFFu) { func_0067D008(D_0077F760[0]->f, D_007E98C0); func_0067B560(); }
        func_002FC4B0(v);
        if (v->data != 0) {
            func_000D6BF0(v->data);
            v->data = 0;
            v->cap = 0;
        }
        SP*& r = v->data;
        SP* p = (SP*)func_000D6BD0(n * 8);
        if (!p) { func_0067D008(D_0077F760[0]->f, D_007D2120); func_0067B560(); }
        r = p;
        v->cap = n;
        copy_init(v, v->data, first, last, Tag());
    }
}
