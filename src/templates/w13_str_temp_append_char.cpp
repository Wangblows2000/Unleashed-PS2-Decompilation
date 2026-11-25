// Family template: builds a string temporary from the C string D_@A0@ (func_000DCC90, string-from-cstr; destroyed by
// func_000D2760 with MW flag -1), appends the character (s8)(n + @N0@) (func_@A1@), passes it to func_@A2@(this,
// &tmp) and returns 0. The second argument is unused. Explicit calls because the string class is unknown (MSL
// basic_string, TENTATIVE); 16-byte temporary.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_STR_TEMP_APPEND_CHAR
#define DEF_W13_STR_TEMP_APPEND_CHAR
struct W13Str16 {
    u32 unk[4];
};
extern "C" void func_000DCC90(W13Str16* self, const char* s);
extern "C" void func_000D2760(W13Str16* self, s32 flags);
#endif
extern "C" char D_@A0@[];
extern "C" void func_@A1@(W13Str16* self, s8 c);
extern "C" void func_@A2@(void* self, W13Str16* s);
extern "C" s32 func_@SELF@(void* self, void* unused, s32 n) {
    W13Str16 tmp;
    func_000DCC90(&tmp, D_@A0@);
    func_@A1@(&tmp, (s8)(n + @N0@));
    func_@A2@(self, &tmp);
    func_000D2760(&tmp, -1);
    return 0;
}
