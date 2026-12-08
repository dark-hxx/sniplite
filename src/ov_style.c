/* Fill styles and drawing colors. Capture, rendering and undo still use the
 * overlay's annotations; screen sampling reads the frozen shot, never the UI. */
#include "ov_style.h"
#include "shot.h"
#include "lang.h"
#include <commdlg.h>
#include <math.h>
#include <xmmintrin.h>

extern unsigned char O[OV_BYTES];
extern uint32_t kColors[9];
extern const uint32_t *ui_pal;
extern bool anno_copy(OvAnno *dst, const OvAnno *src);
extern bool op_push(int kind, int index, OvAnno *old);
extern int prop_tool(void);
extern void pick_style(int size_idx, int color_idx);
extern void text_caret_create(void);
extern void draw_text_in(const RECT *B, const RECT *r, const WCHAR *t, uint32_t color);

typedef struct {
    int min, max, def, step;
} SizeSpec;

enum { SZ_STROKE, SZ_MARKER, SZ_MOSAIC, SZ_TEXT, SZ_NUMBER, SZ_LENS, SZ_COUNT };

static const SizeSpec kSizeSpec[SZ_COUNT] = {
    [SZ_STROKE] = {1, 30, 4, 1},
    [SZ_MARKER] = {4, 60, 16, 2},
    [SZ_MOSAIC] = {3, 40, 10, 1},
    [SZ_TEXT]   = {10, 72, 24, 2},
    [SZ_NUMBER] = {8, 32, 13, 1},
    [SZ_LENS]   = {2, 6, 3, 1},
};

static int tool_size[SZ_COUNT] = {4, 16, 10, 24, 13, 3};
static int arrow_dashed;
static unsigned color_revision;
static COLORREF custom_colors[16];

static int get_int(int at) { int v; memcpy(&v, O + at, sizeof v); return v; }
static void put_int(int at, int v) { memcpy(O + at, &v, sizeof v); }
static HWND owner(void) { HWND h; memcpy(&h, O + OV_HWND, sizeof h); return h; }
static int floor_int(float x) { int n = (int)x; return n - (n > x); }

static float ov_scale(void)
{
    float s;
    memcpy(&s, O + OV_S, sizeof s);
    return s > 0.f ? s : 1.f;
}

static int size_cat(int tool)
{
    switch (tool) {
    case T_MARKER: return SZ_MARKER;
    case T_MOSAIC: return SZ_MOSAIC;
    case T_TEXT:   return SZ_TEXT;
    case T_NUMBER: return SZ_NUMBER;
    case T_LENS:   return SZ_LENS;
    case T_RECT:
    case T_ELLIPSE:
    case T_LINE:
    case T_ARROW:
    case T_PEN:    return SZ_STROKE;
    default:       return -1;
    }
}

void ov_style_reset(void)
{
    arrow_dashed = 0;
    for (int i = 0; i < SZ_COUNT; ++i)
        tool_size[i] = kSizeSpec[i].def;
}

int ov_style_tool_px(int tool)
{
    int cat = size_cat(tool);
    if (cat < 0) return 0;
    if (tool == T_LENS) return tool_size[SZ_LENS];
    return MAXI(1, (int)lroundf((float)tool_size[cat] * ov_scale()));
}

static OvAnno *picked(void)
{
    int index = get_int(OV_PICK);
    OvAnno *ann;
    memcpy(&ann, O + OV_ANN, sizeof ann);
    return index >= 0 && index < get_int(OV_NANN) ? ann + index : NULL;
}

int ov_style_prop_size(void)
{
    if (O[OV_TE_ON]) {
        const SizeSpec *sp = &kSizeSpec[SZ_TEXT];
        return CLAMPI((int)lroundf((float)get_int(OV_TE_PX) / ov_scale()), sp->min, sp->max);
    }
    const OvAnno *a = picked();
    if (a) {
        int cat = size_cat(a->tool);
        if (cat < 0) return 0;
        const SizeSpec *sp = &kSizeSpec[cat];
        if (a->tool == T_LENS) return CLAMPI(a->size, sp->min, sp->max);
        return CLAMPI((int)lroundf((float)a->size / ov_scale()), sp->min, sp->max);
    }
    int cat = size_cat(get_int(OV_TOOL));
    return cat >= 0 ? tool_size[cat] : 0;
}

void ov_style_wheel(int dir)
{
    int step_dir = dir > 0 ? 1 : -1;
    if (O[OV_TE_ON]) {
        const SizeSpec *sp = &kSizeSpec[SZ_TEXT];
        float s = ov_scale();
        int cur = CLAMPI((int)lroundf((float)get_int(OV_TE_PX) / s), sp->min, sp->max);
        int v = CLAMPI(cur + step_dir * sp->step, sp->min, sp->max);
        tool_size[SZ_TEXT] = v;
        int px = MAXI(1, (int)lroundf((float)v * s));
        if (px != get_int(OV_TE_PX)) {
            put_int(OV_TE_PX, px);
            DestroyCaret();
            text_caret_create();
            put_int(OV_ACT_VER, get_int(OV_ACT_VER) + 1);
        }
        return;
    }
    int tool = prop_tool();
    int cat = size_cat(tool);
    if (cat < 0) return;
    const SizeSpec *sp = &kSizeSpec[cat];
    float s = ov_scale();
    OvAnno *a = picked();
    if (a && get_int(OV_DRAG) == DR_NONE) {
        int cur = (tool == T_LENS) ? CLAMPI(a->size, sp->min, sp->max)
                                   : CLAMPI((int)lroundf((float)a->size / s), sp->min, sp->max);
        int v = CLAMPI(cur + step_dir * sp->step, sp->min, sp->max);
        tool_size[cat] = v;
        int px = (tool == T_LENS) ? v : MAXI(1, (int)lroundf((float)v * s));
        if (px != a->size) {
            OvAnno old = {0};
            if (!anno_copy(&old, a) || !op_push(OP_EDIT, get_int(OV_PICK), &old)) return;
            a->size = px;
            put_int(OV_ACT_VER, get_int(OV_ACT_VER) + 1);
        }
    } else {
        int v = CLAMPI(tool_size[cat] + step_dir * sp->step, sp->min, sp->max);
        tool_size[cat] = v;
        if (get_int(OV_DRAG) == DR_DRAW && O[OV_HAS_ACT]) {
            OvAnno *act = (OvAnno *)(O + OV_ACT);
            act->size = ov_style_tool_px(act->tool);
            put_int(OV_ACT_VER, get_int(OV_ACT_VER) + 1);
        }
    }
}

bool ov_style_disabled(int id)
{
    if (id != B_SIZE && id != B_SIZE + 2) return false;
    int cat = size_cat(O[OV_TE_ON] ? T_TEXT : prop_tool());
    if (cat < 0) return true;
    const SizeSpec *sp = &kSizeSpec[cat];
    int sz = ov_style_prop_size();
    return id == B_SIZE ? sz <= sp->min : sz >= sp->max;
}

static bool is_shape(const OvAnno *a) { return a && (a->tool == T_RECT || a->tool == T_ELLIPSE); }

static int button_style(void)
{
    const OvAnno *a = picked();
    if (prop_tool() == T_ARROW) return a ? a->dashed : arrow_dashed;
    return is_shape(a) ? a->fill : get_int(OV_FILL);
}

void ov_style_begin(OvAnno *a)
{
    if (a->tool == T_ARROW) a->dashed = arrow_dashed;
    if (is_shape(a)) a->fill = get_int(OV_FILL);
}

static uint32_t current_color(void)
{
    if (O[OV_TE_ON]) return (uint32_t)get_int(OV_TE_COLOR);
    const OvAnno *a = picked();
    return a ? a->color : kColors[CLAMPI(get_int(OV_COLOR_IDX), 0, 8)];
}

static void apply_color(uint32_t color)
{
    kColors[8] = color & 0xFFFFFF;
    ++color_revision;
    put_int(OV_COLOR_IDX, 8);
    if (O[OV_TE_ON]) {
        put_int(OV_TE_COLOR, (int)kColors[8]);
        put_int(OV_ACT_VER, get_int(OV_ACT_VER) + 1);
    } else {
        pick_style(-1, 8);
    }
}

bool ov_style_command(int id)
{
    if (id == B_SIZE) {
        ov_style_wheel(-1);
        return true;
    }
    if (id == B_SIZE + 1)
        return true;
    if (id == B_SIZE + 2) {
        ov_style_wheel(1);
        return true;
    }
    if (id == B_CUSTOM) {
        HMODULE dll = LoadLibraryW(L"comdlg32.dll");
        if (!dll) return true;
        BOOL (WINAPI *choose)(LPCHOOSECOLORW) = (void *)GetProcAddress(dll, "ChooseColorW");
        uint32_t c = current_color();
        CHOOSECOLORW cc = {0};
        cc.lStructSize = sizeof cc;
        cc.hwndOwner = owner();
        cc.rgbResult = RGB((c >> 16) & 255, (c >> 8) & 255, c & 255);
        cc.lpCustColors = custom_colors;
        cc.Flags = CC_FULLOPEN | CC_RGBINIT;
        if (choose && choose(&cc))
            apply_color((GetRValue(cc.rgbResult) << 16) | (GetGValue(cc.rgbResult) << 8) | GetBValue(cc.rgbResult));
        FreeLibrary(dll);
        return true;
    }
    if (id == B_SAMPLE) {
        O[OV_STYLE_PICK] = !O[OV_STYLE_PICK];
        O[OV_STYLE_SKIP] = 0;
        put_int(OV_HOVER, 0);
        put_int(OV_TIP, 0);
        return true;
    }
    if (id == B_STYLE || id == B_STYLE + 1) {
        int tool = prop_tool();
        if (tool != T_ARROW && tool != T_RECT && tool != T_ELLIPSE) return true;
        int style = id - B_STYLE;
        OvAnno *a = picked();
        if (a && a->style != style) {
            OvAnno old = {0};
            if (!anno_copy(&old, a) || !op_push(OP_EDIT, get_int(OV_PICK), &old)) return true;
            a->style = style;
            put_int(OV_ACT_VER, get_int(OV_ACT_VER) + 1);
        }
        if (tool == T_ARROW) arrow_dashed = style;
        else put_int(OV_FILL, style);
        return true;
    }
    return false;
}

/* on_dblclick has selected the four-point arrow under the mouse. */
void ov_arrow_straighten(void)
{
    OvAnno *a = picked();
    OvAnno old = {0};
    if (!anno_copy(&old, a) || !op_push(OP_EDIT, get_int(OV_PICK), &old)) return;
    a->pt[1] = a->pt[3];
    a->npt = 2;
    put_int(OV_ACT_VER, get_int(OV_ACT_VER) + 1);
}

void ov_style_sample(POINT p)
{
    const Shot *shot = (const Shot *)(O + OV_SHOT);
    /* A virtual desktop can contain gaps between monitors. They have no color. */
    for (int i = 0; i < shot->ntile; ++i) {
        if (shot->tile[i].bits && rect_has(&shot->tile[i].rc, p.x, p.y)) {
            apply_color(shot_pixel(shot, p.x, p.y));
            O[OV_STYLE_PICK] = 0;
            O[OV_STYLE_SKIP] = 1;
            return;
        }
    }
}

uint64_t ov_style_key(void)
{
    /* Bits 0..38 belong to place_toolbar. High bits track style and size changes too. */
    uint32_t ch = (color_revision * 2654435761u) ^ current_color();
    uint32_t color_tag = (ch ^ (ch >> 16)) & 0xFFFFu;
    uint32_t sz = (uint32_t)ov_style_prop_size() & 0x7Fu;
    return ((uint64_t)(button_style() != 0) << 39) | ((uint64_t)(O[OV_STYLE_PICK] != 0) << 40) |
           ((uint64_t)color_tag << 41) | ((uint64_t)sz << 57);
}

bool ov_style_active(int id)
{
    if (id == B_CUSTOM) return current_color() == kColors[8];
    if (id == B_STYLE || id == B_STYLE + 1) return button_style() == id - B_STYLE;
    return id == B_SAMPLE && O[OV_STYLE_PICK];
}

const WCHAR *ov_style_tip(int id)
{
    switch (id) {
    case B_CUSTOM: return T(COLOR_CUSTOM);
    case B_SAMPLE: return T(COLOR_SAMPLE);
    case B_STYLE: return prop_tool() == T_ARROW ? T(ARROW_SOLID) : T(SHAPE_OUTLINE);
    case B_STYLE + 1: return prop_tool() == T_ARROW ? T(ARROW_DASHED) : T(SHAPE_FILL);
    default: return L"";
    }
}

bool ov_style_button(const Surf *s, int id, const RECT *button, const RECT *band)
{
    if (id >= B_SIZE && id <= B_SIZE + 2) {
        float sc = ov_scale();
        if (id == B_SIZE || id == B_SIZE + 2) {
            float cx = (button->left + button->right) * 0.5f;
            float cy = (button->top + button->bottom) * 0.5f;
            float arm = (button->right - button->left) * 0.17f;
            float w = 1.5f * sc;
            if (w < 1.5f) w = 1.5f;
            uint32_t fg = ui_pal[ov_style_disabled(id) ? P_ICON_OFF : P_ICON];
            d_line(s, cx - arm, cy, cx + arm, cy, w, fg, 255);
            if (id == B_SIZE + 2)
                d_line(s, cx, cy - arm, cx, cy + arm, w, fg, 255);
            return true;
        }
        int tool = O[OV_TE_ON] ? T_TEXT : prop_tool();
        int cat = size_cat(tool);
        int sz = ov_style_prop_size();
        if (cat < 0 || sz <= 0)
            return true;
        const SizeSpec *sp = &kSizeSpec[cat];
        int cell = button->bottom - button->top;
        float t = sp->max > sp->min ? (float)(sz - sp->min) / (float)(sp->max - sp->min) : 0.5f;
        t = t < 0.f ? 0.f : t > 1.f ? 1.f : t;
        float r = (2.0f + t * 7.5f) * sc;
        uint32_t dc = (tool == T_MOSAIC) ? ui_pal[P_ICON] : current_color();
        if (dc == ui_pal[P_HIDE])
            dc = ui_pal[P_SHOWN];
        d_disc(s, (float)button->left + cell * 0.5f, (button->top + button->bottom) * 0.5f, r, dc, 255);
        int pad = (int)lroundf(2.f * sc);
        RECT tr = {button->left + cell - pad, button->top, button->right - pad, button->bottom};
        WCHAR txt[16];
        wsprintfW(txt, tool == T_LENS ? L"\x00D7%d" : L"%d", sz);
        draw_text_in(band, &tr, txt, ui_pal[P_ICON]);
        GdiFlush();
        return true;
    }
    if (id != B_SAMPLE && id != B_CUSTOM && id != B_STYLE && id != B_STYLE + 1) return false;
    RECT r = *button;
    int pad = MAXI(3, (r.right - r.left) / 4);
    r = rect_inflate(r, -pad);
    uint32_t color = ui_pal[ov_style_active(id) ? P_ICON_ON : P_ICON];
    if (id == B_CUSTOM) {
        d_fill(s, r, kColors[8]);
        d_frame(s, r, 1, ui_pal[P_SWATCH]);
        float x = (r.left + r.right) * .5f, y = (r.top + r.bottom) * .5f;
        uint32_t ink = ((kColors[8] >> 16 & 255) * 3 + (kColors[8] >> 8 & 255) * 6 + (kColors[8] & 255)) > 1275 ? 0 : 0xFFFFFF;
        float arm = (r.right - r.left) * .25f;
        d_line(s, x - arm, y, x + arm, y, 1.5f, ink, 255);
        d_line(s, x, y - arm, x, y + arm, 1.5f, ink, 255);
        return true;
    }
    if (id == B_SAMPLE) {
        float bs = (float)(button->right - button->left), isz = bs * 0.6f, off = (bs - isz) * 0.5f;
        d_icon(s, IC_EYEDROPPER, (float)button->left + off, (float)button->top + off, isz, color);
        return true;
    }
    if (prop_tool() == T_ARROW) {
        float y = (r.top + r.bottom) * .5f, span = r.right - r.left;
        float w = 2.f * ov_scale();
        if (id == B_STYLE) d_line(s, r.left, y, r.right, y, w, color, 255);
        else {
            d_line(s, r.left, y, r.left + span * .32f, y, w, color, 255);
            d_line(s, r.right - span * .32f, y, r.right, y, w, color, 255);
        }
    } else if (prop_tool() == T_ELLIPSE) {
        if (id == B_STYLE + 1) {
            POINT pt[2] = {{r.left, r.top}, {r.right - 1, r.bottom - 1}};
            OvAnno a = {.tool = T_ELLIPSE, .color = color, .pt = pt, .npt = 2, .fill = 1};
            ov_style_ellipse(&a, s);
        } else {
            d_ellipse(s, (r.left + r.right)*.5f, (r.top + r.bottom)*.5f,
                      (r.right - r.left)*.5f - 1, (r.bottom - r.top)*.5f - 1, 2, color, 255);
        }
    } else if (id == B_STYLE + 1) {
        d_fill(s, r, color);
    } else {
        d_frame(s, r, 2, color);
    }
    return true;
}

/* Four vertical samples give a smooth boundary, with solid spans in between.
 * sqrtss is available on every x64 CPU and needs no C runtime. */
void ov_style_ellipse(const OvAnno *a, const Surf *s)
{
    if (a->npt < 2) return;
    RECT r = rect_corners(a->pt[0], a->pt[a->npt - 1]);
    RECT clip = rect_isect(r, s->clip);
    if (rect_empty(&clip)) return;
    float rx = (r.right - r.left)*.5f, ry = (r.bottom - r.top)*.5f;
    float cx = (r.left + r.right)*.5f, cy = (r.top + r.bottom)*.5f;
    for (int y = clip.top; y < clip.bottom; ++y) {
        float spans[4], narrow = rx, wide = 0;
        for (int i = 0; i < 4; ++i) {
            float v = (y + (i + .5f)*.25f - cy) / ry;
            float w = MAXI(0.f, 1.f - v*v);
            spans[i] = rx * _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(w)));
            narrow = MINI(narrow, spans[i]);
            wide = MAXI(wide, spans[i]);
        }
        int left = MAXI(clip.left, floor_int(cx - wide));
        int right = MINI(clip.right, (int)(cx + wide) + 1);
        int inner_l = CLAMPI((int)(cx - narrow) + 1, left, right);
        int inner_r = CLAMPI((int)(cx + narrow), inner_l, right);
        RECT span = {inner_l, y, inner_r, y + 1};
        d_fill(s, span, a->color);
        for (int x = left; x < right; ++x) {
            if (x == inner_l && inner_r > inner_l) { x = inner_r - 1; continue; }
            float coverage = 0;
            for (int i = 0; i < 4; ++i)
                coverage += MAXI(0.f, MINI((float)x + 1, cx + spans[i]) - MAXI((float)x, cx - spans[i]));
            int alpha = CLAMPI((int)(coverage * 63.75f + .5f), 0, 255);
            if (alpha) {
                RECT pixel = {x, y, x + 1, y + 1};
                d_fill_alpha(s, pixel, a->color, alpha);
            }
        }
    }
}

bool ov_style_hit(const OvAnno *a, POINT p, int margin)
{
    if (!is_shape(a) || a->npt < 2) return false;
    RECT r = rect_corners(a->pt[0], a->pt[a->npt - 1]);
    RECT outer = rect_inflate(r, margin);
    if (!rect_has(&outer, p.x, p.y)) return false;
    if (a->tool == T_RECT) return true;
    float rx = (r.right - r.left)*.5f + margin, ry = (r.bottom - r.top)*.5f + margin;
    float dx = (p.x + .5f - (r.left + r.right)*.5f) / rx;
    float dy = (p.y + .5f - (r.top + r.bottom)*.5f) / ry;
    return dx*dx + dy*dy <= 1.f;
}
