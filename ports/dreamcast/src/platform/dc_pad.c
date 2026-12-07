/* Dev tool (make PAD=bytes): inserts that many bytes of .text before the game objects. Shifts every SH-4 code address
 * without changing executed instructions, to tell address-dependent from timing-dependent behaviour. */
#ifdef DC_PAD
__asm__(".text\n\t.global _dc_text_pad\n_dc_text_pad:\n\t.space " DC_PAD_STR "\n");
#endif
