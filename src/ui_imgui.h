#ifndef IPTV_UI_IMGUI_H
#define IPTV_UI_IMGUI_H

#include <stdint.h>
#include "xsdk/kernel.h"

#ifdef __cplusplus
extern "C" {
#endif

int iptv_imgui_init(void);
typedef struct {
    int screen;
    int selected;
    int item_count;
    const char *heading;
    const char *status;
    const char *const *items;
} IptvUiModel;

void iptv_imgui_frame(uint32_t width, uint32_t height, const IptvUiModel *model,
    const INPUT_GAMEPAD *gamepad, int *requested_screen, int *action, int *selected_item);
void iptv_imgui_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif
