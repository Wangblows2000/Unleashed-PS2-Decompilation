/* One driver for the Maple devices the game does not use (keyboard, mouse, light gun, microphone, camera), in
 * place of KOS's five: those hold 8 KiB of code, key maps and state, and three of them look through all 24 units at every vblank.
 * No other function bits: maple_init prints the names of a driver's functions through maple_pcaps' 64 byte caps_buffer without a limit. All
 * unknown bits together are 460 bytes, written over malloc's sbrk_base and what follows: no memory at boot (c24, 27 Dec 2026). These are 50.
 * There must be one: KOS's detection reads the entry of a device that answered (vbl_chk_subdevs), and without a driver it is NULL.
 * It takes the name of KOS's light gun driver (main.c asks for INIT_LIGHTGUN and not for the other four), which KOS registers
 * first; the list is searched from the last one, so a device that is also a controller, memory card or jump pack gets that driver. */
#include <kos.h>
#include <dc/maple.h>
#include <dc/maple/lightgun.h>

static maple_driver_t none_drv = {
    .functions = MAPLE_FUNC_LIGHTGUN | MAPLE_FUNC_KEYBOARD | MAPLE_FUNC_MICROPHONE | MAPLE_FUNC_CAMERA | MAPLE_FUNC_MOUSE,
    .name = "Not used",
};
void lightgun_init(void) { if (!none_drv.drv_list.le_prev) maple_driver_reg(&none_drv); }
void lightgun_shutdown(void) { maple_driver_unreg(&none_drv); }

/* maple_pcaps (KOS maple_utils.c) writes the names of a driver's or a connected device's functions with sprintf into 64 bytes, without a bound. The driver
 * above keeps within them (47 characters), but a device answers with whatever bits it has. So the bits in hex instead (linked with --wrap) */
const char *__wrap_maple_pcaps(uint32_t functions);
const char *__wrap_maple_pcaps(uint32_t functions) {
    static char hex[9];
    for (int i = 0; i < 8; i++) hex[i] = "0123456789abcdef"[functions >> (28 - 4 * i) & 15];
    return hex;
}
