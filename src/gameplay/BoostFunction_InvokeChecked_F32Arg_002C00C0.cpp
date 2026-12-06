#include "common.h"
extern "C" u32 func_00681AF0(const char*);
extern "C" char* func_000D6BE0(u32);
extern "C" void func_006819D8(char*, const char*);
extern "C" char D_007AD450[];
class CO_00160510_00160490 { public: char* p; CO_00160510_00160490(char*); ~CO_00160510_00160490(); };
struct Str {
    CO_00160510_00160490 h;
    Str(const char* m) : h(func_000D6BE0(func_00681AF0(m) + 1)) { func_006819D8(h.p, m); }
};
class std_exception { public: std_exception() {} virtual ~std_exception() {} };
class std_runtime_error : public std_exception { public: Str s; s32 pad; std_runtime_error(const char* m) : s(m) {} virtual ~std_runtime_error() {} };
class boost_bad_function_call : public std_runtime_error { public: boost_bad_function_call() : std_runtime_error(D_007AD450) {} virtual ~boost_bad_function_call() {} };
extern "C" void func_000D15C0(const std_exception&);
struct VT { void* a; void (*invoke)(void*, f32); };
struct Fn {
    VT* vt; char data[4];
    bool empty() const { return !(vt != 0); }
};
extern "C" void BoostFunction_InvokeChecked_F32Arg(Fn* f, f32 x) {
    if (f->empty()) {
        func_000D15C0(boost_bad_function_call());
    }
    f->vt->invoke(f->data, x);
}
/* BoostFunction_InvokeChecked_F32Arg was func_002C00C0 (address 0x002C00C0); evidence: analysis/naming/names.csv */
