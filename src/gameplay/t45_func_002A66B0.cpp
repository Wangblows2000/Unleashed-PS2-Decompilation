#include "common.h"
struct V { s64 a, b; };
extern "C" void* D_008731A0;
extern "C" V* func_002A6A60(void* d, void* p);
extern "C" V* func_001FF5E0(const V& a, const V& b);
extern "C" int func_001FF6B0(V* v);
extern "C" u8 func_002A66B0(void* x, void* y) {
    V a = *func_002A6A60(D_008731A0, y);
    V c = *func_001FF5E0(V(*func_002A6A60(D_008731A0, x)), a);
    return (u8)func_001FF6B0(&c);
}
