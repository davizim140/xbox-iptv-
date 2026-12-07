#ifndef IPTV_UI_IMGUI_H
#define IPTV_UI_IMGUI_H

#include <stdint.h>
#include "xsdk/kernel.h"

#ifdef __cplusplus
extern "C" {
#endif

int iptv_imgui_init(void);
int iptv_imgui_frame(uint32_t width, uint32_t height, int current_screen, const char *section, const INPUT_GAMEPAD *gamepad);
void iptv_imgui_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif
