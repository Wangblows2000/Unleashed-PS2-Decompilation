/* One driver for every Maple device the game does not use (keyboard, mouse, light gun, microphone, camera, anything unknown), in
 * place of KOS's five: those hold 8 KiB of code, key maps and state, and three of them look through all 24 units at every vblank.
 * There must be one: KOS's detection reads the entry of a device that answered (vbl_chk_subdevs), and without a driver it is NULL.
 * It takes the name of KOS's light gun driver (main.c asks for INIT_LIGHTGUN and not for the other four), which KOS registers
 * first; the list is searched from the last one, so a device that is also a controller, memory card or jump pack gets that driver. */
#include <kos.h>
#include <dc/maple.h>
#include <dc/maple/lightgun.h>

static maple_driver_t none_drv = {
    .functions = MAPLE_FUNC_ANY & ~(MAPLE_FUNC_CONTROLLER | MAPLE_FUNC_MEMCARD | MAPLE_FUNC_LCD | MAPLE_FUNC_CLOCK | MAPLE_FUNC_PURUPURU),
    .name = "Not used",
};
void lightgun_init(void) { if (!none_drv.drv_list.le_prev) maple_driver_reg(&none_drv); }
void lightgun_shutdown(void) { maple_driver_unreg(&none_drv); }
