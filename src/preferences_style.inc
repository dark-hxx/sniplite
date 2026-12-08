#include "ripple.h"
/* Preferences owns one palette, one active ink animation and no idle timer.
 * The look follows macOS System Settings: a tinted sidebar with colored icon
 * tiles, a light canvas holding grouped rounded cards, switches for options and
 * popup buttons for choices. High contrast keeps the system colors. */
typedef struct {
    DWORD *px;  /* top-down 32-bit pixels */
    int w, h;
    int ox, oy; /* the drawing coordinate of px[0] */
} Pix;
enum { LOOK_PLAIN, LOOK_LINK, LOOK_BOX, LOOK_MUTED }; /* GWLP_USERDATA of a preference control */
static const WCHAR kTextWidth[] = L"sniplite.text.width"; /* a switch's label, when its help button follows it */
static struct {
    COLORREF paper, rail, ink, muted, field, selected, card, line, accent, on_accent, off;
    HBRUSH paper_brush, rail_brush, field_brush, card_brush;
    BYTE *glyphs;
    int glyph_size;
    HDC button_dc;
    HBITMAP button_bitmap;
    DWORD *button_bits;
    int button_w, button_h;
    Pix pix; /* where owner drawing lands now */
    bool painting;
    HFONT title, heading, body;
    HWND wave, hover, flip;
    Ripple ripple;
    double last_ink, flip_began;
    bool motion, high, dark;
} style;
/* One tile color per page, as System Settings colors its categories. */
static const COLORREF kTile[] = {RGB(142, 142, 147), RGB(0, 122, 255), RGB(255, 149, 0), RGB(255, 59, 48),
                                 RGB(175, 82, 222),  RGB(50, 173, 230), RGB(88, 86, 214), RGB(99, 99, 102),
                                 RGB(52, 199, 89),   RGB(142, 142, 147)};
_Static_assert(COUNTOF(kTile) == PG_COUNT, "one tile color per page");
static COLORREF ground(HWND h); /* the color a control stands on (preferences_pages.inc) */
static void paint_deck(HWND page, HDC dc); /* the canvas and cards of a page (preferences_pages.inc) */

static int dip(HWND h, int value)
{
    return MulDiv(value, GetDpiForWindow(h), 96);
}
static COLORREF tone(COLORREF a, COLORREF b, int alpha)
{
    return RGB((GetRValue(a) * (255 - alpha) + GetRValue(b) * alpha) / 255,
               (GetGValue(a) * (255 - alpha) + GetGValue(b) * alpha) / 255,
               (GetBValue(a) * (255 - alpha) + GetBValue(b) * alpha) / 255);
}
static void pref_palette(void)
{
    HIGHCONTRASTW hc = {sizeof hc};
    SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof hc, &hc, 0);
    style.high = (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
    style.motion = ripple_motion();
    bool dark = S.cfg.theme == THEME_DARK;
    if (S.cfg.theme == THEME_AUTO) {
        typedef LSTATUS(WINAPI * GetValue)(HKEY, LPCWSTR, LPCWSTR, DWORD, LPDWORD, PVOID, LPDWORD);
        GetValue get = (GetValue)(void *)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "RegGetValueW");
        DWORD light = 1, n = sizeof light;
        if (get && !get(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"AppsUseLightTheme", RRF_RT_REG_DWORD, NULL, &light, &n))
            dark = !light;
    }
    style.dark = dark && !style.high;
    if (style.high) {
        style.paper = style.card = style.field = GetSysColor(COLOR_WINDOW);
        style.rail = GetSysColor(COLOR_BTNFACE);
        style.ink = GetSysColor(COLOR_WINDOWTEXT);
        style.muted = style.line = style.off = GetSysColor(COLOR_GRAYTEXT);
        style.accent = style.selected = GetSysColor(COLOR_HIGHLIGHT);
        style.on_accent = GetSysColor(COLOR_HIGHLIGHTTEXT);
    } else if (dark) {
        style.rail = RGB(37, 37, 39);
        style.paper = RGB(28, 28, 30);
        style.card = RGB(44, 44, 46);
        style.line = RGB(58, 58, 60);
        style.field = RGB(58, 58, 60);
        style.off = RGB(72, 72, 76);
        style.ink = RGB(245, 245, 247);
        style.muted = RGB(152, 152, 157);
        style.accent = style.selected = RGB(10, 132, 255);
        style.on_accent = RGB(255, 255, 255);
    } else {
        style.rail = RGB(237, 237, 240);
        style.paper = RGB(245, 245, 247);
        style.card = RGB(255, 255, 255);
        style.line = RGB(229, 229, 234);
        style.field = RGB(240, 240, 244);
        style.off = RGB(226, 226, 230);
        style.ink = RGB(29, 29, 31);
        style.muted = RGB(134, 134, 139);
        style.accent = style.selected = RGB(0, 122, 255);
        style.on_accent = RGB(255, 255, 255);
    }
    HBRUSH *brushes[] = {&style.paper_brush, &style.rail_brush, &style.field_brush, &style.card_brush};
    COLORREF colors[] = {style.paper, style.rail, style.field, style.card};
    for (int i = 0; i < COUNTOF(brushes); i++) {
        if (*brushes[i])
            DeleteObject(*brushes[i]);
        *brushes[i] = CreateSolidBrush(colors[i]);
    }
    BOOL use_dark = dark && !style.high;
    DwmSetWindowAttribute(S.dlg, 20, &use_dark, sizeof use_dark);
    COLORREF caption = style.high ? 0xFFFFFFFF : style.rail; /* DWMWA_CAPTION_COLOR (Windows 11); default in high contrast */
    DwmSetWindowAttribute(S.dlg, 35, &caption, sizeof caption);
}
static void pref_fonts(HWND h)
{
    HFONT base = (HFONT)SendMessageW(h, WM_GETFONT, 0, 0);
    LOGFONTW lf = {0};
    if (base)
        GetObjectW(base, sizeof lf, &lf);
    lstrcpynW(lf.lfFaceName, T(FONT), LF_FACESIZE);
    lf.lfQuality = CLEARTYPE_QUALITY;
    lf.lfHeight = -dip(h, 14);
    lf.lfWeight = FW_NORMAL;
    if (style.body)
        DeleteObject(style.body);
    style.body = CreateFontIndirectW(&lf);
    lf.lfHeight = -dip(h, 13);
    lf.lfWeight = FW_SEMIBOLD;
    if (style.heading)
        DeleteObject(style.heading);
    style.heading = CreateFontIndirectW(&lf);
    lf.lfHeight = -dip(h, 26);
    lf.lfWeight = FW_BOLD;
    if (style.title)
        DeleteObject(style.title);
    style.title = CreateFontIndirectW(&lf);
}
/* GDI's rounded rectangle, for what is not composed (the scroll bar's thumb). */
static void shape(HDC dc, RECT r, int radius, COLORREF color)
{
    HGDIOBJ pen = SelectObject(dc, GetStockObject(NULL_PEN)), brush = SelectObject(dc, GetStockObject(DC_BRUSH));
    SetDCBrushColor(dc, color);
    RoundRect(dc, r.left, r.top, r.right + 1, r.bottom + 1, radius, radius);
    SelectObject(dc, brush);
    SelectObject(dc, pen);
}

/* ---- antialiased shapes, straight into the pixels being composed ---- */

static DWORD dib_color(COLORREF c)
{
    return (DWORD)GetRValue(c) << 16 | (DWORD)GetGValue(c) << 8 | GetBValue(c);
}
static COLORREF ref_color(DWORD d)
{
    return RGB(d >> 16 & 255, d >> 8 & 255, d & 255);
}
static void px_put(DWORD *d, COLORREF c, float coverage)
{
    if (coverage >= .999f)
        *d = dib_color(c);
    else if (coverage > .002f)
        *d = dib_color(tone(ref_color(*d), c, (int)(coverage * 255.f + .5f)));
}
/* A rounded rectangle by its signed distance: corners are smooth at any radius. With a
 * ring width, only the band of that width inside its edge. */
static void px_shape(float l, float t, float r, float b, float radius, float ring, COLORREF c)
{
    const Pix *p = &style.pix;
    if (!p->px || r <= l || b <= t)
        return;
    GdiFlush();
    float cx = (l + r) * .5f, cy = (t + b) * .5f, hw = (r - l) * .5f, hh = (b - t) * .5f;
    radius = CLAMPI(radius, 0.f, MINI(hw, hh));
    int x0 = MAXI(p->ox, (int)l - 1), y0 = MAXI(p->oy, (int)t - 1);
    int x1 = MINI(p->ox + p->w, (int)r + 1), y1 = MINI(p->oy + p->h, (int)b + 1);
    for (int y = y0; y < y1; y++) {
        float qy = fabsf(y + .5f - cy) - (hh - radius);
        DWORD *row = p->px + (size_t)(y - p->oy) * p->w - p->ox;
        for (int x = x0; x < x1; x++) {
            float qx = fabsf(x + .5f - cx) - (hw - radius), d;
            if (qx <= 0.f && qy <= 0.f)
                d = MAXI(qx, qy) - radius;
            else {
                float ax = MAXI(qx, 0.f), ay = MAXI(qy, 0.f);
                d = sqrtf(ax * ax + ay * ay) - radius;
            }
            float cover = CLAMPI(.5f - d, 0.f, 1.f);
            if (ring > 0.f)
                cover -= CLAMPI(.5f - d - ring, 0.f, 1.f);
            px_put(row + x, c, cover);
        }
    }
}
static void px_round(float l, float t, float r, float b, float radius, COLORREF c)
{
    px_shape(l, t, r, b, radius, 0.f, c);
}
/* Keyboard focus: a ring in the accent, as wide as two pixels at 96 DPI. */
static void focus_ring(HWND h, HDC dc, RECT box, int radius, COLORREF c)
{
    if (!style.pix.px) {
        DrawFocusRect(dc, &box);
        return;
    }
    float w = MAXI(2.f, dip(h, 2));
    px_shape((float)box.left, (float)box.top, (float)box.right, (float)box.bottom, (float)radius, w, c);
}
/* A stroke with round ends from a to b, w wide. */
static void px_line(float ax, float ay, float bx, float by, float w, COLORREF c)
{
    const Pix *p = &style.pix;
    if (!p->px)
        return;
    GdiFlush();
    float half = w * .5f, dx = bx - ax, dy = by - ay, len2 = dx * dx + dy * dy;
    int x0 = MAXI(p->ox, (int)(MINI(ax, bx) - half) - 1), y0 = MAXI(p->oy, (int)(MINI(ay, by) - half) - 1);
    int x1 = MINI(p->ox + p->w, (int)(MAXI(ax, bx) + half) + 2);
    int y1 = MINI(p->oy + p->h, (int)(MAXI(ay, by) + half) + 2);
    for (int y = y0; y < y1; y++) {
        DWORD *row = p->px + (size_t)(y - p->oy) * p->w - p->ox;
        for (int x = x0; x < x1; x++) {
            float qx = x + .5f - ax, qy = y + .5f - ay;
            float k = len2 > 0.f ? CLAMPI((qx * dx + qy * dy) / len2, 0.f, 1.f) : 0.f;
            qx -= k * dx;
            qy -= k * dy;
            px_put(row + x, c, CLAMPI(half + .5f - sqrtf(qx * qx + qy * qy), 0.f, 1.f));
        }
    }
}
static void px_check(RECT box, float w, COLORREF c) /* a check mark filling box */
{
    float l = (float)box.left, t = (float)box.top, s = (float)(box.right - box.left);
    px_line(l + s * .14f, t + s * .54f, l + s * .40f, t + s * .78f, w, c);
    px_line(l + s * .40f, t + s * .78f, l + s * .88f, t + s * .24f, w, c);
}
static void px_chevrons(HWND h, int cx, int cy, COLORREF c) /* the up and down marks of a popup button */
{
    float d = (float)dip(h, 3), g = (float)dip(h, 2), w = MAXI(1.f, dip(h, 15) / 10.f);
    px_line(cx - d, cy - g, (float)cx, cy - g - d, w, c);
    px_line((float)cx, cy - g - d, cx + d, cy - g, w, c);
    px_line(cx - d, cy + g, (float)cx, cy + g + d, w, c);
    px_line((float)cx, cy + g + d, cx + d, cy + g, w, c);
}

static void start_wave(HWND h, int x, int y)
{
    if (!style.motion || !IsWindowEnabled(h))
        return;
    HWND old = style.wave;
    style.wave = h;
    style.ripple.point = (POINT){x, y};
    style.last_ink = style.ripple.began = now_ms();
    if (old && old != h)
        InvalidateRect(old, NULL, FALSE);
    if (!SetTimer(S.dlg, PREF_WAVE_TIMER, USER_TIMER_MINIMUM, NULL))
        style.wave = NULL;
    InvalidateRect(h, NULL, FALSE);
}
static void ink_wave(HWND h, HDC dc, RECT box, COLORREF bg)
{
    if (h != style.wave || h == style.flip)
        return;
    style.last_ink = now_ms();
    double progress = (style.last_ink - style.ripple.began) / RIPPLE_MS;
    if (progress < 0.0 || progress >= 1.0)
        return;
    double left = 1.0 - progress;
    int alpha = (int)(30.0 * left + .5);
    int dx = MAXI(style.ripple.point.x - box.left, box.right - style.ripple.point.x);
    int dy = MAXI(style.ripple.point.y - box.top, box.bottom - style.ripple.point.y);
    int radius = 1 + (int)(sqrt((double)dx * dx + (double)dy * dy) * (1.0 - left * left));
    ripple_ellipse(dc, box, 0, dip(h, 7), style.ripple.point, radius, tone(bg, style.ink, alpha));
}
/* Draw the navigation and help symbols on the same 24-unit grid. Cache coverage rather
 * than color so light, dark, hover and high contrast share the same shapes. */
enum { GLYPH_HELP = PG_COUNT, GLYPH_COUNT };
static void glyph_line(HDC dc, int x, int y, int x2, int y2)
{
    MoveToEx(dc, 10 * x, 10 * y, NULL);
    LineTo(dc, 10 * x2, 10 * y2);
}
static void glyph_path(HDC dc, const POINT *path, int count)
{
    POINT out[16];
    for (int i = 0; i < count; i++)
        out[i] = (POINT){path[i].x * 10, path[i].y * 10};
    Polyline(dc, out, count);
}
#define GLYPH_PATH(...)                                                                                                \
    do {                                                                                                               \
        const POINT points[] = {__VA_ARGS__};                                                                          \
        glyph_path(dc, points, COUNTOF(points));                                                                       \
    } while (0)
static void glyph_draw(HDC dc, int page)
{
    switch (page) {
    case PG_GENERAL: /* Three knobs, with gaps beneath their grips. */
        glyph_line(dc, 3, 5, 8, 5);
        glyph_line(dc, 12, 5, 21, 5);
        Ellipse(dc, 80, 30, 120, 70);
        glyph_line(dc, 3, 12, 14, 12);
        glyph_line(dc, 18, 12, 21, 12);
        Ellipse(dc, 140, 100, 180, 140);
        glyph_line(dc, 3, 19, 6, 19);
        glyph_line(dc, 10, 19, 21, 19);
        Ellipse(dc, 60, 170, 100, 210);
        break;
    case PG_CAPTURE:
        GLYPH_PATH({3, 9}, {3, 4}, {8, 4});
        GLYPH_PATH({16, 4}, {21, 4}, {21, 9});
        GLYPH_PATH({21, 15}, {21, 20}, {16, 20});
        GLYPH_PATH({8, 20}, {3, 20}, {3, 15});
        break;
    case PG_PIN:
        GLYPH_PATH({7, 4}, {17, 4}, {16, 6}, {16, 10}, {19, 13}, {19, 15},
                   {5, 15}, {5, 13}, {8, 10}, {8, 6}, {7, 4});
        glyph_line(dc, 12, 15, 12, 21);
        break;
    case PG_RECORD:
        RoundRect(dc, 25, 60, 150, 182, 30, 30);
        GLYPH_PATH({15, 10}, {21, 7}, {21, 17}, {15, 14});
        break;
    case PG_PICKER:
        GLYPH_PATH({4, 16}, {13, 7}, {17, 11}, {8, 20}, {3, 21}, {4, 16});
        GLYPH_PATH({12, 5}, {19, 12});
        GLYPH_PATH({14, 7}, {17, 4}, {19, 3}, {21, 5}, {20, 7}, {17, 10});
        break;
    case PG_TRANSLATE:
    case PG_OCR:
        GLYPH_PATH({3, 8}, {3, 4}, {7, 4});
        GLYPH_PATH({17, 4}, {21, 4}, {21, 8});
        GLYPH_PATH({3, 16}, {3, 20}, {7, 20});
        GLYPH_PATH({17, 20}, {21, 20}, {21, 16});
        glyph_line(dc, 8, 9, 16, 9);
        glyph_line(dc, 12, 9, 12, 16);
        break;
    case PG_HOTKEYS:
        RoundRect(dc, 20, 55, 220, 187, 32, 32);
        for (int x = 6; x <= 18; x += 4)
            glyph_line(dc, x, 10, x + 1, 10);
        glyph_line(dc, 6, 14, 7, 14);
        glyph_line(dc, 10, 14, 17, 14);
        break;
    case PG_UPDATE:
        MoveToEx(dc, 199, 100, NULL);
        {
            const POINT curve[] = {{186, 54}, {146, 31}, {103, 42},  {62, 51},   {36, 87},   {39, 130},
                                   {44, 179}, {79, 207}, {123, 207}, {149, 207}, {170, 196}, {185, 179}};
            PolyBezierTo(dc, curve, COUNTOF(curve));
        }
        GLYPH_PATH({15, 10}, {20, 10}, {20, 5});
        break;
    case PG_ABOUT:
        Ellipse(dc, 31, 31, 210, 210);
        glyph_line(dc, 12, 11, 12, 17);
        glyph_line(dc, 12, 7, 12, 8);
        break;
    case GLYPH_HELP: {
        Ellipse(dc, 26, 26, 215, 215);
        MoveToEx(dc, 86, 100, NULL);
        const POINT hook[] = {{88, 78}, {103, 70}, {122, 70}, {144, 70}, {155, 82}, {155, 98},
                              {155, 119}, {121, 124}, {121, 146}};
        PolyBezierTo(dc, hook, COUNTOF(hook));
        MoveToEx(dc, 121, 170, NULL);
        LineTo(dc, 121, 173);
        break;
    }
    }
}
#undef GLYPH_PATH

static bool glyph_cache(int size)
{
    if (style.glyphs && style.glyph_size == size)
        return true;
    const int hi = size * 4;
    BITMAPINFO bi = {.bmiHeader = {sizeof(BITMAPINFOHEADER), hi, -hi, 1, 32, BI_RGB}};
    DWORD *bits = NULL;
    HDC dc = CreateCompatibleDC(NULL);
    HBITMAP bmp = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0) : NULL;
    LOGBRUSH lb = {BS_SOLID, RGB(255, 255, 255), 0};
    HPEN pen = ExtCreatePen(PS_GEOMETRIC | PS_SOLID | PS_ENDCAP_ROUND | PS_JOIN_ROUND, 17, &lb, 0, NULL);
    BYTE *m = mem_alloc((size_t)size * size * GLYPH_COUNT);
    bool ok = dc && bmp && bits && pen && m;
    if (ok) {
        HGDIOBJ ob = SelectObject(dc, bmp), op = SelectObject(dc, pen),
                br = SelectObject(dc, GetStockObject(NULL_BRUSH));
        SetMapMode(dc, MM_ANISOTROPIC);
        SetWindowExtEx(dc, 240, 240, NULL);
        SetViewportExtEx(dc, hi, hi, NULL);
        for (int k = 0; k < GLYPH_COUNT; k++) {
            memset(bits, 0, (size_t)hi * hi * sizeof *bits);
            glyph_draw(dc, k);
            GdiFlush();
            for (int y = 0; y < size; y++)
                for (int x = 0; x < size; x++) {
                    unsigned sum = 0;
                    for (int j = 0; j < 4; j++)
                        for (int i = 0; i < 4; i++)
                            sum += bits[(y * 4 + j) * hi + x * 4 + i] & 255;
                    m[(k * size + y) * size + x] = (BYTE)((sum + 8) / 16);
                }
        }
        SelectObject(dc, br);
        SelectObject(dc, op);
        SelectObject(dc, ob);
        mem_free(style.glyphs);
        style.glyphs = m;
        style.glyph_size = size;
    } else
        mem_free(m);
    if (pen)
        DeleteObject(pen);
    if (bmp)
        DeleteObject(bmp);
    if (dc)
        DeleteDC(dc);
    return ok;
}
/* A symbol's coverage blended over the composed pixels, centered vertically in box. */
static void pref_icon(RECT box, int glyph, COLORREF fg)
{
    const Pix *p = &style.pix;
    int width = box.right - box.left, size = MINI(width, 48);
    if (!p->px || size < 1 || !glyph_cache(size))
        return;
    GdiFlush();
    const BYTE *mask = style.glyphs + glyph * size * size;
    int top = (box.top + box.bottom - width) / 2;
    for (int y = 0; y < width; ++y) {
        int row = top + y - p->oy;
        if (row < 0 || row >= p->h)
            continue;
        for (int x = 0; x < width; ++x) {
            int col = box.left + x - p->ox;
            BYTE a = mask[(y * size / width) * size + x * size / width];
            if (a && col >= 0 && col < p->w)
                px_put(p->px + (size_t)row * p->w + col, fg, a / 255.f);
        }
    }
}

static bool is_switch(HWND h)
{
    return ((DWORD)GetWindowLongPtrW(h, GWL_STYLE) & BS_TYPEMASK) == BS_AUTOCHECKBOX &&
           GetWindowLongPtrW(h, GWLP_USERDATA) != LOOK_BOX;
}
/* On the right of the row: an accent track when on, a gray one when off, and a white knob
 * that slides between them once the value changed. */
static void draw_switch(HWND h, RECT r, bool on, bool enabled, COLORREF bg)
{
    float w = (float)dip(h, 40), ht = (float)dip(h, 24);
    float x = r.right - w, y = (float)((r.top + r.bottom - (int)ht) / 2);
    double t = on ? 1.0 : 0.0;
    if (h == style.flip) {
        double k = (now_ms() - style.flip_began) / 150.0;
        if (k >= 0.0 && k < 1.0) {
            k = k * (2.0 - k);
            t = on ? k : 1.0 - k;
        }
    }
    COLORREF track = tone(style.off, style.accent, (int)(t * 255.0 + .5));
    if (!enabled)
        track = tone(track, bg, 110);
    px_round(x, y, x + w, y + ht, ht / 2.f, track);
    float m = (float)dip(h, 2), d = ht - 2.f * m, k = x + m + (float)t * (w - ht);
    COLORREF knob = style.high ? style.paper : enabled ? RGB(255, 255, 255) : tone(RGB(255, 255, 255), bg, 70);
    if (!style.high)
        px_round(k - .6f, y + m - .2f, k + d + .6f, y + m + d + 1.1f, d / 2.f + .6f, tone(track, RGB(0, 0, 0), 46));
    px_round(k, y + m, k + d, y + m + d, d / 2.f, knob);
}
static void box_mark(HWND h, RECT box, bool checked, bool enabled, COLORREF bg)
{
    float l = (float)box.left, t = (float)box.top, r = (float)box.right, b = (float)box.bottom, rad = (float)dip(h, 4);
    if (checked) {
        px_round(l, t, r, b, rad, enabled ? style.accent : style.muted);
        RECT in = box;
        InflateRect(&in, -dip(h, 3), -dip(h, 3));
        px_check(in, MAXI(1.4f, dip(h, 17) / 10.f), style.on_accent);
        return;
    }
    px_round(l, t, r, b, rad, style.high ? style.ink : tone(bg, style.ink, style.dark ? 90 : 60));
    px_round(l + 1.f, t + 1.f, r - 1.f, b - 1.f, rad - 1.f, bg);
}
static void text_in(HDC dc, const WCHAR *text, RECT box, COLORREF fg, UINT flags)
{
    SetTextColor(dc, fg);
    RECT tm = box;
    DrawTextW(dc, text, -1, &tm, flags | DT_CALCRECT);
    box.top += MAXI(0, (box.bottom - box.top - (tm.bottom - tm.top)) / 2);
    DrawTextW(dc, text, -1, &box, flags);
}
static bool show_focus(HWND h)
{
    return GetFocus() == h && !(SendMessageW(h, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
}

static void draw_pref_button(HWND h, HDC dc)
{
    int id = GetDlgCtrlID(h);
    bool nav = id >= PREF_NAV && id < PREF_NAV + PG_COUNT;
    bool sel = nav && id == PREF_NAV + S.active_page;
    DWORD type = (DWORD)GetWindowLongPtrW(h, GWL_STYLE) & BS_TYPEMASK;
    bool check = type == BS_AUTOCHECKBOX, radio = type == BS_AUTORADIOBUTTON;
    bool checked = (check || radio) && SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED;
    bool enabled = IsWindowEnabled(h), focus = show_focus(h);
    bool pushed = (SendMessageW(h, BM_GETSTATE, 0, 0) & BST_PUSHED) != 0, hot = style.hover == h && enabled;
    int look = (int)GetWindowLongPtrW(h, GWLP_USERDATA);
    RECT r;
    GetClientRect(h, &r);
    COLORREF bg = ground(h), fg = enabled ? style.ink : style.muted;
    SetDCBrushColor(dc, bg);
    FillRect(dc, &r, GetStockObject(DC_BRUSH));
    SetBkMode(dc, TRANSPARENT);
    HGDIOBJ orig = SelectObject(dc, style.body);
    WCHAR text[512];
    GetWindowTextW(h, text, COUNTOF(text));
    RECT focus_box = r; /* the row, unless the control has a shape of its own */
    int focus_radius = dip(h, 7);
    COLORREF focus_color = style.high ? style.ink : style.accent;
    if (id >= PREF_HELP && id < PREF_HELP + S_COUNT) {
        focus = false; /* the glyph takes the accent instead */
        int side = MINI(dip(h, 18), MINI(r.right, r.bottom)), x = (r.right - side) / 2;
        RECT glyph = {x, 0, x + side, r.bottom};
        pref_icon(glyph, GLYPH_HELP, hot || focus ? style.accent : style.muted);
    } else if (nav) {
        float top = (float)dip(h, 1), bottom = (float)(r.bottom - dip(h, 1)), rad = (float)dip(h, 7);
        if (sel)
            px_round(0.f, top, (float)r.right, bottom, rad, style.accent);
        else if (hot)
            px_round(0.f, top, (float)r.right, bottom, rad, tone(bg, style.ink, 16));
        COLORREF ink = sel ? style.on_accent : style.ink;
        int left = dip(h, 8);
        if (r.right >= dip(h, 106)) {
            int tile = dip(h, 22), y = (r.bottom - tile) / 2, g = dip(h, 16);
            if (!style.high)
                px_round((float)left, (float)y, (float)(left + tile), (float)(y + tile), (float)dip(h, 6),
                         kTile[id - PREF_NAV]);
            RECT glyph = {left + (tile - g) / 2, y, left + (tile - g) / 2 + g, y + tile};
            pref_icon(glyph, id - PREF_NAV, style.high ? ink : RGB(255, 255, 255));
            left += tile + dip(h, 10);
        }
        RECT label = {left, 0, r.right - dip(h, 6), r.bottom};
        SetTextColor(dc, ink);
        DrawTextW(dc, text, -1, &label, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
        focus_box = (RECT){0, (int)top, r.right, (int)bottom};
        if (sel) {
            InflateRect(&focus_box, -dip(h, 2), -dip(h, 2));
            focus_color = style.on_accent;
            focus_radius = dip(h, 5);
        }
    } else if (check && look != LOOK_BOX) {
        HANDLE width = GetPropW(h, kTextWidth);
        RECT label = {0, 0, width ? (int)(INT_PTR)width : r.right - dip(h, 52), r.bottom};
        text_in(dc, text, label, fg, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
        draw_switch(h, r, checked, enabled, bg);
    } else if (check) {
        int side = dip(h, 16), top = (r.bottom - side) / 2;
        RECT mark = {0, top, side, top + side};
        box_mark(h, mark, checked, enabled, bg);
        RECT label = {side + dip(h, 8), 0, r.right, r.bottom};
        text_in(dc, text, label, fg, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
    } else if (radio) {
        int side = dip(h, 15);
        RECT label = {0, 0, r.right - side - dip(h, 12), r.bottom};
        text_in(dc, text, label, fg, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
        if (checked) {
            RECT mark = {r.right - side, (r.bottom - side) / 2, r.right, (r.bottom - side) / 2 + side};
            px_check(mark, MAXI(1.4f, dip(h, 20) / 10.f), enabled ? style.accent : style.muted);
        }
    } else if (look == LOOK_LINK) {
        if (pushed)
            px_round(0.f, 0.f, (float)r.right, (float)r.bottom, (float)dip(h, 6), tone(bg, style.ink, 14));
        RECT label = {0, 0, r.right - dip(h, 22), r.bottom};
        text_in(dc, text, label, fg, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
        float cx = (float)(r.right - dip(h, 6)), cy = r.bottom / 2.f, d = (float)dip(h, 4), w = MAXI(1.f, dip(h, 16) / 10.f);
        px_line(cx - d, cy - d, cx, cy, w, style.muted);
        px_line(cx, cy, cx - d, cy + d, w, style.muted);
    } else {
        COLORREF face = bg == style.card ? style.field : style.card;
        if (pushed)
            face = tone(face, style.ink, 30);
        else if (hot)
            face = tone(face, style.ink, 12);
        float rad = (float)dip(h, 7);
        if (bg != style.card && !style.dark) {
            px_round(0.f, 0.f, (float)r.right, (float)r.bottom, rad, tone(style.line, style.ink, 20));
            px_round(1.f, 1.f, (float)r.right - 1.f, (float)r.bottom - 1.f, rad - 1.f, face);
        } else
            px_round(0.f, 0.f, (float)r.right, (float)r.bottom, rad, face);
        ink_wave(h, dc, r, face);
        RECT label = r;
        InflateRect(&label, -dip(h, 8), 0);
        text_in(dc, text, label, fg, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
    }
    if (focus)
        focus_ring(h, dc, focus_box, focus_radius, focus_color);
    SelectObject(dc, orig);
}
/* Each control is composed in one 32-bit surface (shared, or its own while another is
 * being composed), so shapes, ink, icon and label reach the screen as one frame. */
static void paint_control(HWND h, HDC target, void (*draw)(HWND, HDC))
{
    RECT r;
    GetClientRect(h, &r);
    if (!target || r.right <= 0 || r.bottom <= 0)
        return;
    if (!style.painting && !style.button_dc)
        style.button_dc = CreateCompatibleDC(target);
    if (!style.painting && style.button_dc && (r.right > style.button_w || r.bottom > style.button_h)) {
        int w = MAXI(r.right, style.button_w), ht = MAXI(r.bottom, style.button_h);
        BITMAPINFO bi = {.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -ht, 1, 32, BI_RGB}};
        DWORD *bits = NULL;
        HBITMAP bmp = CreateDIBSection(target, &bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
        if (bmp) {
            SelectObject(style.button_dc, bmp);
            if (style.button_bitmap)
                DeleteObject(style.button_bitmap);
            style.button_bitmap = bmp;
            style.button_bits = bits;
            style.button_w = w;
            style.button_h = ht;
        }
    }
    bool shared = !style.painting && style.button_dc && r.right <= style.button_w && r.bottom <= style.button_h;
    HDC dc = shared ? style.button_dc : CreateCompatibleDC(target);
    DWORD *bits = shared ? style.button_bits : NULL;
    HBITMAP own = NULL;
    HGDIOBJ old = NULL;
    if (!shared && dc) {
        BITMAPINFO bi = {.bmiHeader = {sizeof(BITMAPINFOHEADER), r.right, -r.bottom, 1, 32, BI_RGB}};
        own = CreateDIBSection(target, &bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
        if (own)
            old = SelectObject(dc, own);
    }
    Pix saved = style.pix;
    bool was = style.painting;
    if (dc && bits) {
        style.pix = (Pix){bits, shared ? style.button_w : r.right, shared ? style.button_h : r.bottom, 0, 0};
        style.painting = true;
        draw(h, dc);
        GdiFlush();
        BitBlt(target, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
    } else {
        style.pix = (Pix){0};
        draw(h, target); /* no surface to be had: the labels at least */
    }
    style.pix = saved;
    style.painting = was;
    if (!shared) {
        if (own) {
            SelectObject(dc, old);
            DeleteObject(own);
        }
        if (dc)
            DeleteDC(dc);
    }
}

static LRESULT CALLBACK pref_button_proc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data)
{
    if (m == WM_PAINT || m == WM_PRINTCLIENT || (m == WM_PRINT && (l & PRF_CLIENT))) {
        PAINTSTRUCT ps;
        HDC dc = m == WM_PAINT ? BeginPaint(h, &ps) : (HDC)w;
        paint_control(h, dc, draw_pref_button);
        if (m == WM_PAINT)
            EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_ERASEBKGND)
        return 1;
    int cid = GetDlgCtrlID(h);
    bool sw = is_switch(h);
    if (cid >= PREF_HELP && cid < PREF_HELP + S_COUNT) {
        if ((m == WM_MOUSEMOVE && style.hover != h) || m == WM_SETFOCUS || m == BM_CLICK ||
            (m == WM_KEYDOWN && (w == VK_SPACE || w == VK_RETURN)))
            show_tip(h, g_tr[cid - PREF_HELP], false);
        if (tip_anchor == h && (m == WM_KILLFOCUS || m == WM_NCDESTROY ||
            (m == WM_MOUSELEAVE && GetFocus() != h)))
            hide_tip();
        if (m == WM_GETDLGCODE && w == VK_ESCAPE && tip_anchor == h)
            return DLGC_WANTMESSAGE;
        if (m == WM_KEYDOWN && w == VK_ESCAPE && tip_anchor == h) {
            hide_tip();
            return 0;
        }
    }
    if (cid >= PREF_NAV && cid < PREF_NAV + PG_COUNT) {
        if (m == WM_GETDLGCODE && (w == VK_UP || w == VK_DOWN || w == VK_HOME || w == VK_END))
            return DLGC_WANTMESSAGE;
        if (m == WM_KEYDOWN && (w == VK_UP || w == VK_DOWN || w == VK_HOME || w == VK_END)) {
            int page = w == VK_HOME  ? 0
                       : w == VK_END ? PG_COUNT - 1
                                     : (cid - PREF_NAV + PG_COUNT + (w == VK_DOWN ? 1 : -1)) % PG_COUNT;
            HWND next = S.nav[page];
            SetFocus(next);
            SendMessageW(S.dlg, WM_COMMAND, MAKEWPARAM(PREF_NAV + page, BN_CLICKED), (LPARAM)next);
            return 0;
        }
    }
    /* Switches answer with their knob; the other buttons with ink. */
    if (!sw) {
        if (m == BM_CLICK && h != style.wave && GetFocus() == h) {
            RECT r;
            GetClientRect(h, &r);
            start_wave(h, r.right / 2, r.bottom / 2);
        }
        if (m == WM_LBUTTONDOWN)
            start_wave(h, GET_X_LPARAM(l), GET_Y_LPARAM(l));
        if (m == WM_KEYDOWN && (w == VK_SPACE || w == VK_RETURN) && !(l & (1L << 30))) {
            RECT r;
            GetClientRect(h, &r);
            start_wave(h, r.right / 2, r.bottom / 2);
        }
    }
    if (m == WM_MOUSEMOVE && style.hover != h) {
        HWND old = style.hover;
        style.hover = h;
        TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
        TrackMouseEvent(&t);
        if (old)
            InvalidateRect(old, NULL, FALSE);
        InvalidateRect(h, NULL, FALSE);
    }
    if (m == WM_MOUSELEAVE && style.hover == h) {
        style.hover = NULL;
        InvalidateRect(h, NULL, FALSE);
    }
    if (m == WM_NCDESTROY) {
        if (style.wave == h)
            style.wave = NULL;
        if (style.hover == h)
            style.hover = NULL;
        if (style.flip == h)
            style.flip = NULL;
        RemovePropW(h, kTextWidth);
    }
    /* Only input and BM_CLICK turn a switch; BM_SETCHECK from code jumps. */
    bool turns = sw && (m == WM_LBUTTONUP || m == WM_KEYUP || m == BM_CLICK);
    LRESULT before = turns ? SendMessageW(h, BM_GETCHECK, 0, 0) : 0;
    LRESULT result = S.subclass_default(h, m, w, l);
    if (turns && IsWindow(h) && SendMessageW(h, BM_GETCHECK, 0, 0) != before && IsWindowVisible(h)) {
        style.flip = h;
        style.flip_began = now_ms();
        start_wave(h, 0, 0);
    }
    if (m == BM_SETCHECK || m == WM_SETFOCUS || m == WM_KILLFOCUS || m == WM_ENABLE || m == WM_SETTEXT ||
        m == WM_UPDATEUISTATE || m == BM_SETSTATE || m == WM_LBUTTONUP || m == WM_CAPTURECHANGED)
        InvalidateRect(h, NULL, FALSE);
    return result;
}

/* Keep the native combo's selection, keyboard navigation, list and accessible
 * role. Its face is a popup button; the chosen row of its list takes the accent. */
static void combo_row(HWND h, HDC dc, RECT r, int index, UINT state)
{
    bool selected = !!(state & ODS_SELECTED), enabled = IsWindowEnabled(h);
    COLORREF bg = selected ? style.accent : style.card;
    COLORREF fg = !enabled ? style.muted : selected ? style.on_accent : style.ink;
    SetDCBrushColor(dc, bg);
    FillRect(dc, &r, GetStockObject(DC_BRUSH));
    int len = (int)SendMessageW(h, CB_GETLBTEXTLEN, index, 0);
    WCHAR txt[256];
    if (len < 0 || len >= COUNTOF(txt))
        return;
    SendMessageW(h, CB_GETLBTEXT, index, (LPARAM)txt);
    HGDIOBJ old = SelectObject(dc, style.body);
    r.left += dip(h, 10);
    r.right -= dip(h, 6);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, fg);
    DrawTextW(dc, txt, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(dc, old);
}
static void combo_face(HWND h, HDC dc)
{
    RECT r;
    GetClientRect(h, &r);
    COLORREF bg = ground(h);
    SetDCBrushColor(dc, bg);
    FillRect(dc, &r, GetStockObject(DC_BRUSH));
    bool enabled = IsWindowEnabled(h);
    COLORREF face = bg == style.card ? style.field : style.card;
    COLORREF fg = enabled ? style.ink : style.muted;
    float rad = (float)dip(h, 7);
    if (style.high || (bg != style.card && !style.dark)) {
        px_round(0.f, 0.f, (float)r.right, (float)r.bottom, rad, style.high ? style.ink : style.line);
        px_round(1.f, 1.f, r.right - 1.f, r.bottom - 1.f, rad - 1.f, face);
    } else
        px_round(0.f, 0.f, (float)r.right, (float)r.bottom, rad, face);
    WCHAR txt[256];
    GetWindowTextW(h, txt, COUNTOF(txt));
    HGDIOBJ old = SelectObject(dc, style.body);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, fg);
    RECT label = r;
    label.left += dip(h, 10);
    label.right -= dip(h, 26);
    DrawTextW(dc, txt, -1, &label, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
    px_chevrons(h, r.right - dip(h, 13), r.bottom / 2, enabled ? tone(style.muted, style.ink, 110) : style.muted);
    SelectObject(dc, old);
    if (show_focus(h))
        focus_ring(h, dc, r, dip(h, 7), style.high ? style.ink : style.accent);
}
/* The native combo draws its depressed face directly to a DC when its popup
 * releases capture. A transparent-to-input child owns the displayed pixels,
 * including during those synchronous draws. The combo still owns all input. */
static LRESULT CALLBACK combo_cover_proc(HWND cover, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data)
{
    if (m == WM_NCHITTEST)
        return HTTRANSPARENT;
    if (m == WM_ERASEBKGND)
        return 1;
    if (m == WM_PAINT || m == WM_PRINTCLIENT || (m == WM_PRINT && (l & PRF_CLIENT))) {
        PAINTSTRUCT ps;
        HDC dc = m == WM_PAINT ? BeginPaint(cover, &ps) : (HDC)w;
        paint_control(GetParent(cover), dc, combo_face);
        if (m == WM_PAINT)
            EndPaint(cover, &ps);
        return 0;
    }
    return S.subclass_default(cover, m, w, l);
}
static void fit_combo_cover(HWND h, HWND cover)
{
    RECT r;
    if (GetClientRect(h, &r))
        SetWindowPos(cover, HWND_TOP, 0, 0, r.right, r.bottom, SWP_NOACTIVATE);
}
#define PREF_COMBO_COVER 1
static LRESULT CALLBACK pref_combo_proc(HWND h, UINT msg, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data)
{
    if (msg == WM_PAINT || msg == WM_PRINTCLIENT || (msg == WM_PRINT && (l & PRF_CLIENT))) {
        PAINTSTRUCT ps;
        HDC dc = msg == WM_PAINT ? BeginPaint(h, &ps) : (HDC)w;
        paint_control(h, dc, combo_face);
        if (msg == WM_PAINT)
            EndPaint(h, &ps);
        return 0;
    }
    if (msg == WM_ERASEBKGND)
        return 1;
    LRESULT result = S.subclass_default(h, msg, w, l);
    HWND cover = IsWindow(h) ? GetDlgItem(h, PREF_COMBO_COVER) : NULL;
    if (msg == WM_SIZE && cover)
        fit_combo_cover(h, cover);
    if (msg == CB_SETCURSEL || msg == WM_SETFOCUS || msg == WM_KILLFOCUS || msg == WM_ENABLE ||
        msg == CB_SHOWDROPDOWN || msg == WM_KEYUP || msg == WM_MOUSELEAVE || msg == WM_CAPTURECHANGED ||
        msg == WM_LBUTTONUP || msg == WM_UPDATEUISTATE || msg == WM_SETFONT) {
        if (cover)
            InvalidateRect(cover, NULL, FALSE);
        else if (IsWindow(h))
            InvalidateRect(h, NULL, FALSE);
    }
    return result;
}
