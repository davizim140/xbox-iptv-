#ifndef IPTV_UI_IMGUI_H
#define IPTV_UI_IMGUI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int iptv_imgui_init(void);
void iptv_imgui_frame(uint32_t width, uint32_t height, const char *section);
void iptv_imgui_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif
