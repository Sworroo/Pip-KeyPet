#include "character.h"
#include "moods.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include "character_pixels.h"

/* The artwork is an opaque RGB565 image in flash. Expressions only dirty a small overlay. */
enum { SIZE = 320, FACE_W = 160, FACE_H = 78, FACE_TOP = 24 };
enum { INK = 0x4b2c25 };
typedef struct { int x, y; } point_t;
typedef struct { lv_draw_buf_t *buf; int x, y; } layer_t;
typedef struct { int center, eyes, mouth, spacing; } features_t;

static lv_obj_t *portrait, *expression;
static layer_t face;
static int drawn_id = CHAR_PIP;
static int last_pose, last_x, last_y, last_lid, last_wink;

static const features_t features[] = {
    [CHAR_CHIIKAWA] = {160, 147, 174, 36},
    [CHAR_HACHIWARE] = {160, 151, 177, 39},
    [CHAR_MOMONGA] = {134, 165, 190, 38},
    [CHAR_USAGI] = {160, 166, 192, 34},
};

#define PORTRAIT(tile) { \
    .header = {.magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_RGB565, .w = SIZE, .h = SIZE, .stride = SIZE * 2}, \
    .data_size = SIZE * SIZE * 2, .data = (const uint8_t *)(character_pixels + (tile) * SIZE * SIZE), \
}
static const lv_image_dsc_t images[] = {
    [CHAR_CHIIKAWA] = PORTRAIT(0),
    [CHAR_HACHIWARE] = PORTRAIT(1),
    [CHAR_MOMONGA] = PORTRAIT(2),
    [CHAR_USAGI] = PORTRAIT(3),
};

const char *character_name(int id)
{
    static const char *const names[] = {"", "Чикава", "Хачиварэ", "Момонга", "Усаги"};
    return id >= CHAR_CHIIKAWA && id < CHAR_COUNT ? names[id] : "";
}

static void span(layer_t *l, int y, int left, int right, uint32_t color)
{
    y -= l->y;
    left -= l->x;
    right -= l->x;
    int width = l->buf->header.w, height = l->buf->header.h;
    if (y < 0 || y >= height || right < 0 || left >= width) return;
    if (left < 0) left = 0;
    if (right >= width) right = width - 1;
    uint32_t *row = (uint32_t *)(l->buf->data + y * l->buf->header.stride);
    for (int x = left; x <= right; x++) row[x] = 0xff000000u | color;
}

static void oval(layer_t *l, int x, int y, int rx, int ry, uint32_t color)
{
    for (int dy = -ry; dy <= ry; dy++) {
        float t = (float)dy / ry;
        int width = (int)(rx * sqrtf(1 - t * t));
        span(l, y + dy, x - width, x + width, color);
    }
}

static void polygon(layer_t *l, const point_t *p, int n, uint32_t color)
{
    int top = p[0].y, bottom = top;
    for (int i = 1; i < n; i++) {
        if (p[i].y < top) top = p[i].y;
        if (p[i].y > bottom) bottom = p[i].y;
    }
    for (int y = top; y < bottom; y++) {
        int cross[12], count = 0;
        for (int i = 0, j = n - 1; i < n; j = i++) {
            if ((p[i].y > y) == (p[j].y > y)) continue;
            int x = p[i].x + (y - p[i].y) * (p[j].x - p[i].x) / (p[j].y - p[i].y);
            int k = count++;
            while (k > 0 && cross[k - 1] > x) cross[k] = cross[k - 1], k--;
            cross[k] = x;
        }
        for (int i = 0; i + 1 < count; i += 2) span(l, y, cross[i], cross[i + 1], color);
    }
}

#define POLY(layer, color, ...) do { \
    const point_t points[] = {__VA_ARGS__}; \
    polygon(layer, points, sizeof points / sizeof points[0], color); \
} while (0)

static void stroke(layer_t *l, int x1, int y1, int x2, int y2, int radius, uint32_t color)
{
    int steps = abs(x2 - x1) + abs(y2 - y1);
    if (steps == 0) steps = 1;
    for (int i = 0; i <= steps; i++)
        oval(l, x1 + (x2 - x1) * i / steps, y1 + (y2 - y1) * i / steps, radius, radius, color);
}

static void arc(int x, int y, int width, int bend, int radius)
{
    for (int dx = -width; dx <= width; dx++)
        oval(&face, x + dx, y + bend * (width * width - dx * dx) / (width * width), radius, radius, INK);
}

enum { CALM, SMILE, LOVE, SAD, ANGRY, STARTLED, SLEEPY, ASLEEP, DIZZY, WARY, SHY };

static int mood_pose(int mood)
{
    switch (mood) {
    case PIP_HAPPY: case PIP_CHEEKY: case PIP_YES: case PIP_CONTENT: case PIP_COMFY: case PIP_SMUG: return SMILE;
    case PIP_LOVE: return LOVE;
    case PIP_SAD: case PIP_HURT: case PIP_LONELY: case PIP_DESPONDENT: case PIP_GLOOMY:
    case PIP_SICK: case PIP_NAUSEOUS: return SAD;
    case PIP_ANNOYED: case PIP_ANGRY: case PIP_FURIOUS: case PIP_RAGE: case PIP_OUCH: case PIP_NO:
    case PIP_SWEARING: case PIP_INDIGNANT: case PIP_BELLIGERENT: return ANGRY;
    case PIP_SURPRISED: case PIP_SHOCKED: case PIP_AMAZED: case PIP_AFRAID: case PIP_DISMAYED: return STARTLED;
    case PIP_TIRED: case PIP_EXHAUSTED: case PIP_STONED: case PIP_SLEEPY: case PIP_DULL: return SLEEPY;
    case PIP_ASLEEP: return ASLEEP;
    case PIP_DIZZY: return DIZZY;
    case PIP_SKEPTICAL: case PIP_SUSPICIOUS: case PIP_DISGUSTED: case PIP_CYNICAL:
    case PIP_PUZZLED: case PIP_CURIOUS: case PIP_BORED: return WARY;
    case PIP_NERVOUS: case PIP_SHY: return SHY;
    default: return CALM;
    }
}

static void heart(int x, int y, uint32_t color)
{
    oval(&face, x - 4, y - 3, 5, 5, color);
    oval(&face, x + 4, y - 3, 5, 5, color);
    POLY(&face, color, {x - 9, y - 2}, {x + 9, y - 2}, {x, y + 10});
}

static void eyes_and_mouth(int id, int pose, int dx, int dy, int lid, int wink)
{
    const features_t *f = &features[id];
    const bool bright_eyes = id == CHAR_MOMONGA;
    const int y = f->eyes;
    for (int side = -1; side <= 1; side += 2) {
        int x = f->center + side * f->spacing;
        if (pose == ANGRY || pose == SAD || pose == WARY) {
            int tilt = pose == ANGRY ? -5 : pose == SAD ? 4 : side * 3;
            stroke(&face, x - 10, y - 17 - side * tilt, x + 10, y - 17 + side * tilt, 2, INK);
        }
        if (lid >= 2 || (side > 0 && wink) || pose == ASLEEP || pose == SMILE) {
            int bend = pose == SMILE ? -5 : 3;
            arc(x, y, 10, bend, 2);
        } else if (pose == LOVE) heart(x, y, 0xb02e66);
        else if (pose == DIZZY) {
            stroke(&face, x - 6, y - 6, x + 6, y + 6, 2, INK);
            stroke(&face, x - 6, y + 6, x + 6, y - 6, 2, INK);
        } else {
            int height = pose == SLEEPY || lid == 1 ? 4 : pose == STARTLED || bright_eyes ? 13 : 10;
            oval(&face, x + dx, y + dy, bright_eyes ? 12 : 9, height, INK);
            if (bright_eyes && height > 4) oval(&face, x + dx, y + dy + 4, 8, 6, 0x87629d);
            if (height > 4) oval(&face, x + dx - 2, y + dy - 4, 3, 3, 0xfff4e9);
        }
    }
    int center = f->center, mouth = f->mouth;
    if (pose == STARTLED || pose == ASLEEP || pose == DIZZY) {
        oval(&face, center, mouth + 4, 7, pose == STARTLED ? 10 : 5, INK);
        return;
    }
    if (pose == SMILE || pose == LOVE || (id == CHAR_USAGI && pose == CALM)) {
        oval(&face, center, mouth + 4, 13, 8, INK);
        oval(&face, center, mouth + 7, 8, 3, 0xc76b82);
        return;
    }
    int bend = pose == SAD || pose == ANGRY ? -4 : 4;
    arc(center - 5, mouth, 5, bend, 2);
    arc(center + 5, mouth, 5, bend, 2);
    if (pose == SHY || pose == SAD) {
        uint32_t tint = pose == SHY ? 0xba516b : 0x75a7bf;
        oval(&face, center - f->spacing - 15, y + 20, 5, 3, tint);
        oval(&face, center + f->spacing + 15, y + 20, 5, 3, tint);
    }
}

void character_create(lv_obj_t *parent)
{
    portrait = lv_image_create(parent);
    lv_obj_center(portrait);
    expression = lv_canvas_create(parent);
    character_visible(false);
}

void character_visible(bool visible)
{
    lv_obj_set_flag(portrait, LV_OBJ_FLAG_HIDDEN, !visible);
    lv_obj_set_flag(expression, LV_OBJ_FLAG_HIDDEN, !visible);
}

bool character_draw(int id, int mood, float gaze_x, float gaze_y, float closed, float wink)
{
    if (!face.buf) {
        face.buf = lv_draw_buf_create(FACE_W, FACE_H, LV_COLOR_FORMAT_ARGB8888, 0);
        if (!face.buf) return false;
        lv_canvas_set_draw_buf(expression, face.buf);
    }
    if (drawn_id != id) {
        lv_image_set_src(portrait, &images[id]);
        face.x = features[id].center - FACE_W / 2;
        face.y = features[id].eyes - FACE_TOP;
        lv_obj_align(expression, LV_ALIGN_CENTER, face.x + FACE_W / 2 - SIZE / 2, face.y + FACE_H / 2 - SIZE / 2);
        drawn_id = id;
        last_pose = -1;
    }
    int pose = mood_pose(mood);
    int lid = closed > 0.64f ? 2 : closed > 0.27f ? 1 : 0;
    int one_eye = wink > 0.6f;
    bool moving_eyes = pose != LOVE && pose != SMILE && pose != ASLEEP && pose != DIZZY && lid < 2;
    int x = moving_eyes ? (int)roundf(3 * gaze_x) * 2 : 0;
    int y = moving_eyes ? (int)roundf(2 * gaze_y) * 2 : 0;
    if (last_pose == pose && last_x == x && last_y == y && last_lid == lid && last_wink == one_eye) return false;
    last_pose = pose, last_x = x, last_y = y, last_lid = lid, last_wink = one_eye;
    lv_draw_buf_clear(face.buf, NULL);
    eyes_and_mouth(id, pose, x, y, lid, one_eye);
    lv_obj_invalidate(expression);
    return true;
}
