/*
 * func_00497BB0 -- SLUS_218.46, 0x00497BB0, 4032 bytes. Names are placeholders.
 * Calls func_00498B70, then 27 times pushes `new CC_000F3E00(global, functor)` onto the list object at
 * D_00898230 (func_00109BB0 = insert at end(), end sentinel at D_00898234), then sets D_00873878 = 1.
 * The functor temporary looks like a boost::function (vtable pointer + buffer, clear() on destruction).
 * TENTATIVE: all types and meanings.
 */
#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct FnVt { void (*manager)(void* in, void* out, int op); };
struct Fn {
    FnVt* vt;
    char buf[0x18];
    Fn() : vt(0) {}
    ~Fn() {
        if (vt) {
            if (vt->manager) vt->manager(buf, buf, 1);
            vt = 0;
        }
    }
};
class CC_000F3E00 { public: char pad[0x18]; CC_000F3E00(void* g, const Fn& f); };
struct It {
    void* n;
    It(void* p) : n(p) {}
    It(const It& o) : n(o.n) {}
};
struct List;
extern "C" It func_00109BB0(List* l, It pos, void* const& x);
struct List {
    void* head;
    char end_[8];
    void push_back(void* const& x) { func_00109BB0(this, It(end_), x); }
};
extern "C" List D_00898230;
extern "C" u8 D_00873878;
extern "C" void func_00498B70();
extern "C" void* D_00872618;
extern "C" Fn func_00498C90();
extern "C" void* D_0087261C;
extern "C" Fn func_001989D0();
extern "C" void* D_00872620;
extern "C" Fn func_00198BB0();
extern "C" void* D_00872624;
extern "C" Fn func_00198D90();
extern "C" void* D_00872628;
extern "C" Fn func_00198FB0();
extern "C" void* D_00872640;
extern "C" Fn func_001991D0();
extern "C" void* D_00872644;
extern "C" Fn func_001993B0();
extern "C" void* D_00872648;
extern "C" Fn func_00199590();
extern "C" void* D_0087262C;
extern "C" Fn func_00199770();
extern "C" void* D_00872630;
extern "C" Fn func_00199950();
extern "C" void* D_0087264C;
extern "C" Fn func_00199B30();
extern "C" void* D_00872650;
extern "C" Fn func_00199F40();
extern "C" void* D_00872654;
extern "C" Fn func_0019A160();
extern "C" void* D_00872658;
extern "C" Fn func_0019A540();
extern "C" void* D_00872634;
extern "C" Fn func_0019A790();
extern "C" void* D_0087265C;
extern "C" Fn func_0019AA30();
extern "C" void* D_00872660;
extern "C" Fn func_0019ACD0();
extern "C" void* D_00872638;
extern "C" Fn func_0019AF70();
extern "C" void* D_00872664;
extern "C" Fn func_0019B240();
extern "C" void* D_00872668;
extern "C" Fn func_0019B420();
extern "C" void* D_0087266C;
extern "C" Fn func_0019B640();
extern "C" void* D_0087263C;
extern "C" Fn func_0019B970();
extern "C" void* D_00872670;
extern "C" Fn func_00498E00();
extern "C" void* D_00872674;
extern "C" Fn func_00498F70();
extern "C" void* D_00872678;
extern "C" Fn func_004990E0();
extern "C" void* D_0087267C;
extern "C" Fn func_004992E0();
extern "C" void func_00497BB0() {
    func_00498B70();
    D_00898230.push_back(new CC_000F3E00(D_00872618, func_00498C90()));
    D_00898230.push_back(new CC_000F3E00(D_0087261C, func_001989D0()));
    D_00898230.push_back(new CC_000F3E00(D_00872620, func_00198BB0()));
    D_00898230.push_back(new CC_000F3E00(D_00872624, func_00198D90()));
    D_00898230.push_back(new CC_000F3E00(D_00872628, func_00198FB0()));
    D_00898230.push_back(new CC_000F3E00(D_00872640, func_001991D0()));
    D_00898230.push_back(new CC_000F3E00(D_00872644, func_001993B0()));
    D_00898230.push_back(new CC_000F3E00(D_00872648, func_00199590()));
    D_00898230.push_back(new CC_000F3E00(D_0087262C, func_00199770()));
    D_00898230.push_back(new CC_000F3E00(D_00872630, func_00199950()));
    D_00898230.push_back(new CC_000F3E00(D_0087264C, func_00199B30()));
    D_00898230.push_back(new CC_000F3E00(D_00872650, func_00199F40()));
    D_00898230.push_back(new CC_000F3E00(D_00872654, func_0019A160()));
    D_00898230.push_back(new CC_000F3E00(D_00872658, func_0019A540()));
    D_00898230.push_back(new CC_000F3E00(D_00872634, func_0019A790()));
    D_00898230.push_back(new CC_000F3E00(D_0087265C, func_0019AA30()));
    D_00898230.push_back(new CC_000F3E00(D_00872660, func_0019ACD0()));
    D_00898230.push_back(new CC_000F3E00(D_00872638, func_0019AF70()));
    D_00898230.push_back(new CC_000F3E00(D_00872664, func_0019B240()));
    D_00898230.push_back(new CC_000F3E00(D_00872668, func_0019B420()));
    D_00898230.push_back(new CC_000F3E00(D_0087266C, func_0019B640()));
    D_00898230.push_back(new CC_000F3E00(D_0087263C, func_0019B970()));
    D_00898230.push_back(new CC_000F3E00(D_00872670, func_00498E00()));
    D_00898230.push_back(new CC_000F3E00(D_00872674, func_00498F70()));
    D_00898230.push_back(new CC_000F3E00(D_00872678, func_004990E0()));
    D_00898230.push_back(new CC_000F3E00(D_0087267C, func_004992E0()));
    D_00898230.push_back(new CC_000F3E00(0, Fn()));
    D_00873878 = 1;
}
