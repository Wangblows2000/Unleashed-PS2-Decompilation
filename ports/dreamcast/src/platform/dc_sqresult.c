/* Script objects of a failed script call (ld --wrap, Makefile GAME_WRAPS; docs/COMPATIBILITY.md "Script object results").
 *
 * Two functions of the script library return a SquirrelObject through a hidden result pointer and leave it unwritten
 * when the script fails (the original source throws there; the game is built without exceptions, so they just return):
 *   func_001F5A30                 (out, closure, this)   run a closure
 *   SquirrelObject_CompileScript  (out, text, name)      compile a script
 * The callers use the object all the same (func_0030A0C0 pushes it to the VM and releases it), so its type and pointer are
 * whatever the caller's stack held. It happens on every boot: attract.nut runs movie_list.nut, which ends with "the
 * index 'CMovie' does not exist". Reference-counted types have bit 27 (0x08000000) set. An old return address into
 * paged code (0x40xxxxxx) does not, and nothing happened; one into resident code or KOS (0x8Cxxxxxx) does, and
 * sq_pushobject counts a reference through the word after it: a TLB miss, or a silent write into other memory. Which of
 * the two it is depends on the link layout and on where a page-in blocked the thread. On the PS2 no code address has the bit.
 *
 * Here the result is a null object before the call, which is what the library's other functions return on failure
 * (func_001F5340). On success the original constructs the object over it (a null object holds no reference).
 * tests/translator/test_sq_result.py finds every function of this kind in the decomp and fails if one is not wrapped. */
#include <stdint.h>

void *SquirrelObject_Construct(void *o);    /* vtable, OT_NULL */
int32_t __real_func_001F5A30(void *out, void *closure, void *self);
int32_t __real_SquirrelObject_CompileScript(void *out, const void *text, const char *name);

int32_t __wrap_func_001F5A30(void *out, void *closure, void *self) {
    SquirrelObject_Construct(out);
    return __real_func_001F5A30(out, closure, self);
}
int32_t __wrap_SquirrelObject_CompileScript(void *out, const void *text, const char *name) {
    SquirrelObject_Construct(out);
    return __real_SquirrelObject_CompileScript(out, text, name);
}
