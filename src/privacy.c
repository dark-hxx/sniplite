/* Local WeChat/QQ screenshot analysis. The chat background separates the avatar,
 * sender label and bubble, independently of the avatar's shape or picture. */
#include "privacy.h"

typedef struct {
    PrivacyMasks *masks;
    RECT bounds;
    int count;
    const Img *im;
} Regions;

static void add_region(Regions *r, RECT box, int margin)
{
    box = rect_isect(rect_inflate(box, margin), r->bounds);
    if (rect_empty(&box) || r->count < 0) return;
    for (int i = 0; i < r->count; ++i) {
        RECT overlap = rect_isect(box, r->masks->rect[i]);
        if (rect_eq(&overlap, &box)) return;
    }
    if (r->count == PRIVACY_MAX_RECTS) r->count = -1;
    else r->masks->rect[r->count++] = box;
}

static bool digit(WCHAR c)
{
    return (c >= L'0' && c <= L'9') || (c >= L'０' && c <= L'９');
}

static bool word_char(WCHAR c)
{
    return digit(c) || (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || c == L'_' || c == L'-';
}

static bool han(WCHAR c) { return c >= 0x3400 && c <= 0x9fff; }
static bool space(WCHAR c) { return c == L' ' || c == 0x3000 || c == L'\t'; }

static bool starts(const WCHAR *s, int n, const WCHAR *word)
{
    int k = lstrlenW(word);
    return n >= k && !memcmp(s, word, k * sizeof *s);
}

/* URLs are opaque: neither their user info nor numeric path or query is a match. */
static int url_end(const WCHAR *s, int n)
{
    static const WCHAR *const prefixes[] = {L"https://", L"http://", L"www."};
    for (int i = 0; i < COUNTOF(prefixes); ++i) {
        int k = lstrlenW(prefixes[i]);
        if (n < k || CompareStringOrdinal(s, k, prefixes[i], k, TRUE) != CSTR_EQUAL) continue;
        while (k < n && (word_char(s[k]) || (s[k] >= 33 && s[k] <= 126 && s[k] != L'<' && s[k] != L'>') || han(s[k]))) ++k;
        return k;
    }
    return 0;
}

/* The CTC peaks are in recognizer reading order (top to bottom for turned text).
 * Split between adjacent peaks, including the outer OCR padding at either end. */
static int boundary(const WCHAR *centers, int n, int at, int extent)
{
    if (!at) return 0;
    if (at == n) return extent;
    return (int)(((int64_t)centers[at-1] + centers[at]) * extent / 131070);
}

static bool foreground(uint32_t pixel, uint32_t bg);

/* OCR peaks localize a glyph but may fall slightly off its optical center.
 * On a chat bubble, a blank column between glyphs gives the exact cut. */
static int glyph_cut(const Img *im, RECT line, int x, int pad, bool left)
{
    int radius = MAXI(2, (line.bottom - line.top) / 4);
    for (int d = 0; d <= radius; ++d) {
        for (int side = 0; side < (d ? 2 : 1); ++side) {
            int col = x + (side == left ? d : -d);
            if (col < line.left || col >= line.right) continue;
            const uint32_t *p = im->px + (size_t)line.top * im->w + col;
            uint32_t bg = *p;
            int y = line.top + 1;
            for (; y < line.bottom; ++y) {
                p += im->w;
                if (foreground(*p, bg)) break;
            }
            if (y == line.bottom) return col;
        }
    }
    return x + (left ? -pad : pad);
}

static void mask_span(Regions *regions, const OcrLine *line, const WCHAR *centers, int first, int end)
{
    RECT box = line->rc;
    int w = box.right - box.left, h = box.bottom - box.top;
    int pad = MAXI(2, MINI(w, h) / 7);
    if (centers) {
        if (h * 2 >= w * 3) {
            box.bottom = box.top + boundary(centers, line->len, end, h);
            box.top += boundary(centers, line->len, first, h);
        } else {
            box.right = end == line->len ? box.right + pad :
                glyph_cut(regions->im, line->rc, box.left + boundary(centers, line->len, end, w), pad, false);
            box.left = !first ? box.left - pad :
                glyph_cut(regions->im, line->rc, box.left + boundary(centers, line->len, first, w), pad, true);
            box.top -= pad;
            box.bottom += pad;
            pad = 0;
        }
    }
    add_region(regions, box, pad);
}

static int number_end(const WCHAR *s, int n, int min_digits)
{
    int digits = 0, end = 0;
    for (int i = 0; i < n; ++i) {
        if (digit(s[i])) { ++digits; end = i + 1; }
        else if (!space(s[i]) && s[i] != L'-' && s[i] != L'(' && s[i] != L')') break;
    }
    return digits >= min_digits ? end : 0;
}

/* Prefer a sender name seen elsewhere on this screenshot. OCR often removes
 * the visible space between a Chinese @mention and the following sentence. */
static int mention_end(const OcrOut *ocr, const WCHAR *s, int n)
{
    if (!n) return 0;
    if (digit(s[0])) return number_end(s, n, 1);
    int best = 0;
    for (int i = 0; i < ocr->n; ++i) {
        const OcrLine *ln = &ocr->line[i];
        const WCHAR *name = ocr->chars.p + ln->text;
        int k = 0;
        while (k < ln->len && k < n && name[k] == s[k]) ++k;
        if (k > best && (k == ln->len || space(name[k]))) best = k;
    }
    if (best) return best;
    int k = 0;
    while (k < n && (han(s[k]) || word_char(s[k]) || s[k] == L'(' || s[k] == L')')) ++k;
    return k;
}

typedef enum { VALUE_NAME, VALUE_ID, VALUE_TEXT, VALUE_CODE } ValueKind;
static int labeled_value(const WCHAR *s, int n, int *first)
{
    static const struct { const WCHAR *label; ValueKind kind; } labels[] = {
        {L"我叫", VALUE_NAME}, {L"姓名", VALUE_NAME}, {L"名字叫", VALUE_NAME}, {L"名字是", VALUE_NAME},
        {L"电话号码", VALUE_ID}, {L"電話號碼", VALUE_ID}, {L"电话", VALUE_ID}, {L"電話", VALUE_ID},
        {L"手机号", VALUE_ID}, {L"手機號", VALUE_ID}, {L"微信号", VALUE_ID}, {L"微信號", VALUE_ID},
        {L"QQ号", VALUE_ID}, {L"QQ號", VALUE_ID}, {L"身份证号", VALUE_ID}, {L"身份證號", VALUE_ID},
        {L"身份证", VALUE_ID}, {L"身份證", VALUE_ID}, {L"银行卡", VALUE_ID}, {L"銀行卡", VALUE_ID},
        {L"验证码", VALUE_CODE}, {L"驗證碼", VALUE_CODE}, {L"住址", VALUE_TEXT},
        {L"收货地址", VALUE_TEXT}, {L"收貨地址", VALUE_TEXT}, {L"密码", VALUE_TEXT}, {L"密碼", VALUE_TEXT},
        {L"我是", VALUE_NAME}
    };
    for (int i = 0; i < COUNTOF(labels); ++i) {
        if (!starts(s, n, labels[i].label)) continue;
        int k = lstrlenW(labels[i].label);
        if (labels[i].label[0] == L'我' && labels[i].label[1] == L'是' &&
            (n < 4 || n > 7 || !han(s[k]))) continue;
        while (k < n && (space(s[k]) || s[k] == L'是' || s[k] == L'为' || s[k] == L'為' ||
                         s[k] == L':' || s[k] == L'：' || s[k] == L'=')) ++k;
        *first = k;
        if (k == n || url_end(s+k, n-k)) return 0;
        if (labels[i].kind == VALUE_CODE) {
            int digits = number_end(s+k, n-k, 4);
            return digits ? k + digits : 0;
        }
        if (labels[i].kind == VALUE_ID && digit(s[k])) {
            k += number_end(s+k, n-k, 1);
            if (k < n && (s[k] == L'X' || s[k] == L'x')) ++k;
        } else {
            while (k < n && (word_char(s[k]) || (labels[i].kind != VALUE_ID && han(s[k])) ||
                   (labels[i].kind == VALUE_TEXT && s[k] > 32 && s[k] < 127 && s[k] != L',' && s[k] != L';'))) ++k;
        }
        return k > *first ? k : 0;
    }
    return 0;
}

static void mask_text(Regions *r, const OcrOut *ocr, const OcrLine *line, bool whole_line)
{
    const WCHAR *s = ocr->chars.p + line->text;
    const WCHAR *centers = whole_line ? NULL : ocr->centers.p + line->text;
    int n = line->len;
    for (int i = 0; i < n;) {
        int url = url_end(s+i, n-i);
        if (url) { i += url; continue; }
        int first = i, end = i;
        if (s[i] == L'@' || s[i] == L'＠') {
            int name = mention_end(ocr, s+i+1, n-i-1);
            if (name) {
                end = i + 1 + name;
                /* An email local part, or a quoted sender immediately before ": @". */
                while (first && (word_char(s[first-1]) || s[first-1] == L'.' || s[first-1] == L'+')) --first;
                if (first < i)
                    while (end < n && (word_char(s[end]) || s[end] == L'.')) ++end;
                int colon = first;
                while (colon && space(s[colon-1])) --colon;
                if (colon && (s[colon-1] == L'：' || s[colon-1] == L':')) {
                    first = colon-1;
                    while (first && (word_char(s[first-1]) || han(s[first-1]))) --first;
                }
            }
        } else if (digit(s[i])) {
            end += number_end(s+i, n-i, 5);
        } else if (starts(s+i, n-i, L"wxid_")) {
            end += 5;
            while (end < n && word_char(s[end])) ++end;
        } else {
            int offset = 0;
            end += labeled_value(s+i, n-i, &offset);
            first += offset;
        }
        if (end <= i) { ++i; continue; }
        mask_span(r, line, centers, first, end);
        if (whole_line) return;
        i = end;
    }
}

static bool foreground(uint32_t pixel, uint32_t bg)
{
    for (int shift = 0; shift <= 16; shift += 8) {
        int delta = (int)((pixel >> shift) & 255) - (int)((bg >> shift) & 255);
        if (delta < -5 || delta > 5) return true;
    }
    return false;
}

/* Sample chat margins and interior. Exact colors retain the small difference
 * between the white/grey bubbles and background in the light themes. */
static uint32_t background(const Img *im)
{
    uint32_t colors[8] = {0};
    int votes[8] = {0};
    for (int y = 0; y < im->h; y += MAXI(1, im->h / 40))
        for (int x = 0; x < im->w; x += MAXI(1, im->w / 64)) {
            uint32_t c = im->px[(size_t)y * im->w + x] & 0xffffff;
            int i = 0;
            while (i < 8 && votes[i] && colors[i] != c) ++i;
            if (i < 8) { colors[i] = c; ++votes[i]; }
            else for (i = 0; i < 8; ++i) --votes[i];
        }
    int best = 0;
    for (int i = 1; i < 8; ++i)
        if (votes[i] > votes[best]) best = i;
    return colors[best];
}

/* Require text next to the candidate at avatar height (or just below the
 * nickname). This rejects standalone square icons elsewhere in the window. */
static bool beside_message(RECT a, const OcrOut *ocr, bool left)
{
    int size = a.bottom - a.top;
    for (int i = 0; i < ocr->n; ++i) {
        RECT t = ocr->line[i].rc;
        int gap = left ? t.left - a.right : a.left - t.right;
        int mid = (t.top + t.bottom) / 2 - a.top;
        if (gap >= -size / 12 && gap <= size * 3 / 2 && mid >= -size / 8 && mid <= size * 3 / 2)
            return true;
    }
    return false;
}

/* A group label sits on the plain chat background with a blank row before
 * the bubble. Walk its ink columns, including short names missed by OCR. */
static void sender_label(const Img *im, uint32_t bg, RECT a, bool left, Regions *r)
{
    int size = a.bottom - a.top, dir = left ? 1 : -1;
    int origin = left ? a.right + size / 8 : a.left - size / 8 - 1;
    int reach = left ? im->w - origin : origin + 1;
    int probe = MINI(reach, size * 3 / 2), split = -1;
    for (int y = a.top + size / 2; y >= a.top + size / 4; --y) {
        int x = 0;
        for (; x < probe; ++x)
            if (foreground(im->px[(size_t)y * im->w + origin + dir * x], bg)) break;
        if (x == probe) { split = y; break; }
    }
    if (split <= a.top || probe <= 0) return;
    int first = -1, last = -1;
    for (int x = 0; x < reach; ++x) {
        if (x - last > (last < 0 ? size : size / 2)) break;
        for (int y = a.top; y < split; ++y) {
            if (foreground(im->px[(size_t)y * im->w + origin + dir * x], bg)) {
                if (first < 0) first = x;
                last = x;
                break;
            }
        }
    }
    if (first >= 0) {
        int x1 = origin + dir * first, x2 = origin + dir * last;
        add_region(r, (RECT){MINI(x1,x2), a.top, MAXI(x1,x2) + 1, split}, MAXI(2, size / 16));
    }
}

/* Four-connected foreground components on a reduced grid. A one-cell border
 * keeps the flood fill bounded. Both round and rounded-square avatars have
 * a near-square bounding box with substantial foreground coverage. */
static bool avatars(const Img *im, const OcrOut *ocr, Regions *r)
{
    int step = MAXI(2, (MAXI(im->w, im->h) + 1599) / 1600);
    int cols = (im->w + step - 1) / step + 2, rows = (im->h + step - 1) / step + 2;
    int cells = cols * rows;
    BYTE *grid = mem_alloc(cells);
    int *queue = mem_alloc((size_t)cells * sizeof(int));
    if (!grid || !queue) { mem_free(grid); mem_free(queue); return false; }
    uint32_t bg = background(im);
    for (int y = 0; y < im->h; y += step)
        for (int x = 0; x < im->w; x += step)
            grid[(y / step + 1) * cols + x / step + 1] = foreground(im->px[(size_t)y * im->w + x], bg);
    int offset[] = {-1, 1, -cols, cols};
    for (int seed = cols; seed < cells - cols; ++seed) {
        if (!grid[seed]) continue;
        int n = 1, x0 = cols, x1 = 0, y0 = rows, y1 = 0;
        grid[seed] = 0;
        queue[0] = seed;
        for (int i = 0; i < n; ++i) {
            int p = queue[i], x = p % cols, y = p / cols;
            x0 = MINI(x0,x); x1 = MAXI(x1,x); y0 = MINI(y0,y); y1 = MAXI(y1,y);
            for (int j = 0; j < 4; ++j) {
                int next = p + offset[j];
                if (grid[next]) { grid[next] = 0; queue[n++] = next; }
            }
        }
        int w = x1 - x0 + 1, h = y1 - y0 + 1;
        if (h * step < 16 || h * step > 256 || w * 100 < h * 85 || w * 100 > h * 116 ||
            n * 100 < w * h * 53) continue;
        RECT a = {(x0 - 1) * step, (y0 - 1) * step, MINI(im->w, x1 * step), MINI(im->h, y1 * step)};
        bool left = a.left + a.right < im->w;
        if (!beside_message(a, ocr, left)) {
            left = !left; /* a sidebar or an asymmetric crop can move the chat column */
            if (!beside_message(a, ocr, left)) continue;
        }
        add_region(r, a, step);
        sender_label(im, bg, a, left, r);
    }
    mem_free(queue);
    mem_free(grid);
    return true;
}

int privacy_detect(const Img *im, const OcrOut *ocr, bool whole_line, PrivacyMasks *masks)
{
    Regions r = {masks, {0, 0, im->w, im->h}, 0, im};
    if (!avatars(im, ocr, &r)) return -1;
    if (!whole_line && ocr->centers.n != ocr->chars.n) return -1;
    for (int i = 0; i < ocr->n; ++i) mask_text(&r, ocr, &ocr->line[i], whole_line);
    return r.count;
}
