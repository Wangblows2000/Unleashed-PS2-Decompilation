#pragma once
#include <stdint.h>
void dc_stack_register(uintptr_t lo, uintptr_t hi, const char *name, int id, int fill);
void dc_stack_unregister(uintptr_t lo);
void dc_stack_guard_main(void);
void dc_stack_report(void);
void dc_stack_check(const char *where);       /* hot paths: DC_STACK_RR stacks per call, round robin */
void dc_stack_check_all(const char *where);   /* every stack */
