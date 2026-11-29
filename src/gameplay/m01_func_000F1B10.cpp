#include "common.h"
extern "C" void func_000F1B30(s64* p, s32 n, const s64* v);
extern "C" void func_000F1B10(s64* first, s64* last, const s64* v) { func_000F1B30(first, last - first, v); }
