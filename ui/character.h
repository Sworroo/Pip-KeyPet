#pragma once
#include "lvgl.h"

/* IDs are stored on the device and used by the panel. Keep their order stable. */
enum { CHAR_PIP, CHAR_CHIIKAWA, CHAR_HACHIWARE, CHAR_MOMONGA, CHAR_USAGI, CHAR_COUNT };

const char *character_name(int id);
void character_create(lv_obj_t *parent);
void character_visible(bool visible);
bool character_draw(int id, int mood, float gaze_x, float gaze_y, float closed, float wink);
