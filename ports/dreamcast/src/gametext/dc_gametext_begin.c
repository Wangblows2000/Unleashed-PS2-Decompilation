/* Game-code range marker (docs/ABI_AUDIT.md section 34). Linked right BEFORE @build/game/objs.list (Makefile
 * GAME_LINK): the linker script's `*(.text .stub .text.* ...)` places input sections in input-file order, so every
 * resident game object's text lies in [dc_gametext_begin, dc_gametext_end); platform objects come before, stubs.o /
 * fnptr.o / wide_ind.o and the libraries after. Cold game objects are in .cold [__cold_start, __cold_game_end)
 * (tests/mem/coldsplit.py). dc_ps2k_thread.c preempts a token holder asynchronously only at a pc in these ranges. */
__asm__(".text\n\t.balign 4\n\t.globl _dc_gametext_begin\n_dc_gametext_begin:\n");
