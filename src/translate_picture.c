/* OCR coordinates remain image pixels; scaling is confined to the preview. */
#include "translate_picture.h"
#include "translate_offline.h"
#include "image.h"
#include "pin.h"
#include "lang.h"

static bool image_copy(Img *dst, const Img *src)
{
    if (!img_create(dst, src->w, src->h)) return false;
    memcpy(dst->px, src->px, (size_t)src->w * src->h * 4);
    return true;
}
TrPicture *tr_picture_create(const Img *image, const OcrOut *layout)
{
    TrPicture *p = mem_alloc(sizeof *p);
    if (!p) return NULL;
    p->refs = 1;
    if (!image_copy(&p->original, image)) { tr_picture_release(p); return NULL; }
    p->layout.line = mem_alloc((size_t)layout->n * sizeof(OcrLine));
    str_addn(&p->layout.chars, layout->chars.p, layout->chars.n);
    if (!p->layout.line || p->layout.chars.n != layout->chars.n) { tr_picture_release(p); return NULL; }
    memcpy(p->layout.line, layout->line, (size_t)layout->n * sizeof(OcrLine));
    p->layout.n = layout->n;
    return p;
}
void tr_picture_release(TrPicture *p)
{
    if (!p || InterlockedDecrement(&p->refs)) return;
    img_destroy(&p->original); mem_free(p->layout.line); str_free(&p->layout.chars); mem_free(p);
}
static COLORREF background(const Img *im, RECT r)
{
    /* Sample the border rather than the glyphs; quantization tolerates antialiasing. */
    unsigned *bins = mem_alloc(4096 * sizeof(unsigned));
    if (!bins) return RGB(255, 255, 255);
    unsigned count = 0; COLORREF color = RGB(255, 255, 255);
    for (int y = MAXI(0, r.top - 2); y < MINI(im->h, r.bottom + 2); y++)
        for (int x = MAXI(0, r.left - 2); x < MINI(im->w, r.right + 2); x++) {
            if (y > r.top && y < r.bottom - 1 && x > r.left && x < r.right - 1) continue;
            uint32_t c = im->px[(size_t)y * im->w + x];
            unsigned b = ((c >> 12) & 0xf00) | ((c >> 8) & 0xf0) | ((c >> 4) & 15);
            if (++bins[b] > count) { count = bins[b]; color = RGB((c >> 16) & 255, (c >> 8) & 255, c & 255); }
        }
    mem_free(bins);
    return color;
}
static bool render(HDC dc, const Img *source, RECT box, const WCHAR *text, int line_height)
{
    RECT bounds = {0, 0, source->w, source->h}; box = rect_isect(box, bounds);
    if (rect_empty(&box)) return false;
    COLORREF bg = background(source, box);
    HBRUSH brush = CreateSolidBrush(bg);
    if (!brush) return false;
    bool filled = FillRect(dc, &box, brush) != 0; DeleteObject(brush);
    if (!filled) return false;
    SetTextColor(dc, GetRValue(bg) * 299 + GetGValue(bg) * 587 + GetBValue(bg) * 114 > 140000 ? RGB(0,0,0) : RGB(255,255,255));
    SetBkMode(dc, TRANSPARENT);
    int lo = 6, hi = MAXI(6, MINI(256, line_height)), fit = 0;
    while (lo <= hi) {
        int size = (lo + hi) / 2;
        HFONT font = CreateFontW(-size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
        if (!font) return false;
        HGDIOBJ old = SelectObject(dc, font);
        RECT measure = {0, 0, box.right - box.left, 0};
        DrawTextW(dc, text, -1, &measure, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL);
        bool fits = measure.bottom <= box.bottom - box.top && measure.right <= box.right - box.left;
        SelectObject(dc, old); DeleteObject(font);
        if (fits) fit = size, lo = size + 1; else hi = size - 1;
    }
    if (!fit) return false;
    HFONT font = CreateFontW(-fit, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    if (!font) return false;
    HGDIOBJ old = SelectObject(dc, font);
    DrawTextW(dc, text, -1, &box, DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL);
    SelectObject(dc, old); DeleteObject(font); return true;
}
void tr_picture_run(TrPicture *p, const TrService *service, const WCHAR *source, const WCHAR *target,
                    HANDLE cancel, TrResult *result, Img *image)
{
    double began = now_ms(); result->code = TR_EMPTY;
    if (!p->layout.n) return;
    if (p->layout.n > 256) { result->code = TR_LIMIT; return; }
    BITMAPINFO info = {0}; info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = p->original.w; info.bmiHeader.biHeight = -p->original.h;
    info.bmiHeader.biPlanes = 1; info.bmiHeader.biBitCount = 32;
    void *pixels = NULL; HDC dc = CreateCompatibleDC(NULL);
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, NULL, 0);
    if (!dc || !bitmap) { if (bitmap) DeleteObject(bitmap); if (dc) DeleteDC(dc); result->code = TR_NETWORK; return; }
    HGDIOBJ old = SelectObject(dc, bitmap);
    memcpy(pixels, p->original.px, (size_t)p->original.w * p->original.h * 4);
    typedef struct { Str text; RECT box; int height; } Paragraph;
    Paragraph *paragraphs = mem_alloc(256 * sizeof *paragraphs);
    TrResult *translated = mem_alloc(256 * sizeof *translated);
    const WCHAR **texts = mem_alloc(256 * sizeof *texts);
    int count = 0;
    bool fits = true; result->code = TR_OK;
    if (!paragraphs || !translated || !texts) result->code = TR_NETWORK;
    for (int i = 0; result->code == TR_OK && i < p->layout.n;) {
        OcrLine *line = &p->layout.line[i++]; RECT box = line->rc;
        int height = box.bottom - box.top;
        Str *text = &paragraphs[count].text;
        str_addn(text, p->layout.chars.p + line->text, line->len);
        /* Only adjacent, left-aligned lines in the same column become a paragraph. */
        while (i < p->layout.n) {
            OcrLine *next = &p->layout.line[i]; RECT r = next->rc;
            int overlap = MINI(box.right, r.right) - MAXI(box.left, r.left);
            if (r.top < box.bottom || r.top - box.bottom > height * 3 / 4 ||
                (r.left - box.left > height || box.left - r.left > height) || overlap * 10 < MINI(box.right - box.left, r.right - r.left) * 7 ||
                r.bottom - r.top > height * 3 / 2 || r.bottom - r.top < height / 2) break;
            str_add(text, L"\n"); str_addn(text, p->layout.chars.p + next->text, next->len);
            box = rect_union(box, r); i++;
        }
        paragraphs[count].box = box; paragraphs[count].height = height;
        texts[count] = text->p ? text->p : L""; count++;
    }
    if (result->code == TR_OK && service->type == TR_OFFLINE)
        tr_offline_batch(texts, count, source, target, 120, cancel, translated);
    for (int i = 0; result->code == TR_OK && i < count; i++) {
        TrResult *r = &translated[i];
        if (service->type != TR_OFFLINE) tr_run(service, texts[i], source, target, cancel, r);
        if (r->code != TR_OK) {
            result->code = r->code; result->status = r->status; result->error = r->error; break;
        }
        if (result->text.n) str_add(&result->text, L"\r\n");
        str_add(&result->text, r->text.p);
        fits = render(dc, &p->original, paragraphs[i].box, r->text.p, paragraphs[i].height) && fits;
    }
    if (result->code == TR_OK && fits) {
        GdiFlush(); /* GDI clears alpha only in the regions it painted. */
        RECT bounds = {0, 0, p->original.w, p->original.h};
        for (int i = 0; i < count; i++) {
            RECT box = rect_isect(paragraphs[i].box, bounds);
            for (int y = box.top; y < box.bottom; y++) for (int x = box.left; x < box.right; x++)
                ((uint32_t *)pixels)[(size_t)y * p->original.w + x] |= 0xff000000;
        }
    }
    for (int i = 0; i < count; i++) { str_free(&paragraphs[i].text); str_free(&translated[i].text); }
    mem_free(texts); mem_free(translated); mem_free(paragraphs);
    if (WaitForSingleObject(cancel, 0) == WAIT_OBJECT_0) result->code = TR_CANCEL;
    if (result->code == TR_OK) {
        if (!fits) result->code = TR_LAYOUT;
        else if (!img_create(image, p->original.w, p->original.h)) result->code = TR_NETWORK;
        else {
            GdiFlush(); memcpy(image->px, pixels, (size_t)image->w * image->h * 4);
        }
    }
    SelectObject(dc, old); DeleteObject(bitmap); DeleteDC(dc); result->ms = now_ms() - began;
}

enum { PIC_SWITCH = 1, PIC_COPY, PIC_SAVE, PIC_PIN };
typedef struct { Img original, translated; bool show_original; float scale; HFONT font; } Preview;
static void preview_font(HWND h, Preview *p)
{
    HFONT old = p->font;
    p->font = CreateFontW(-(int)(14 * p->scale), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    for (int i = 1; i <= 4; i++) SendDlgItemMessageW(h, i, WM_SETFONT, (WPARAM)p->font, TRUE);
    if (old) DeleteObject(old);
}
static LRESULT CALLBACK preview_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    Preview *p = (Preview *)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (m == WM_NCCREATE) { p = ((CREATESTRUCTW *)lp)->lpCreateParams; SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)p); }
    if (!p) return DefWindowProcW(h, m, wp, lp);
    if (m == WM_GETMINMAXINFO) {
        MINMAXINFO *info = (MINMAXINFO *)lp;
        info->ptMinTrackSize.x = (int)(800 * p->scale); info->ptMinTrackSize.y = (int)(320 * p->scale); return 0;
    }
    if (m == WM_SIZE) {
        RECT r; GetClientRect(h, &r); int gap = (int)(8 * p->scale), height = (int)(32 * p->scale);
        for (int i = 1; i <= 4; i++) MoveWindow(GetDlgItem(h, i), gap + (i - 1) * (r.right - gap) / 4, gap,
            MAXI(1, (r.right - gap) / 4 - gap), height, TRUE);
        InvalidateRect(h, NULL, TRUE); return 0;
    }
    if (m == WM_DPICHANGED) {
        p->scale = HIWORD(wp) / 96.f; preview_font(h, p); RECT *r = (RECT *)lp;
        SetWindowPos(h, NULL, r->left, r->top, r->right-r->left, r->bottom-r->top, SWP_NOZORDER); return 0;
    }
    if (m == WM_PAINT) {
        PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps); RECT r; GetClientRect(h, &r);
        FillRect(dc, &r, (HBRUSH)(COLOR_APPWORKSPACE + 1)); r.top += (int)(48 * p->scale);
        Img *image = p->show_original ? &p->original : &p->translated;
        int w = r.right, height = image->h * (int64_t)w / image->w;
        if (height > r.bottom - r.top) { height = MAXI(1, r.bottom - r.top); w = image->w * (int64_t)height / image->h; }
        BITMAPINFO info = {0}; info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = image->w; info.bmiHeader.biHeight = -image->h;
        info.bmiHeader.biPlanes = 1; info.bmiHeader.biBitCount = 32;
        SetStretchBltMode(dc, HALFTONE);
        StretchDIBits(dc, (r.right-w)/2, r.top+(r.bottom-r.top-height)/2, w, height, 0, 0, image->w, image->h,
            image->px, &info, DIB_RGB_COLORS, SRCCOPY);
        EndPaint(h, &ps); return 0;
    }
    if (m == WM_COMMAND) {
        Img *image = p->show_original ? &p->original : &p->translated;
        if (LOWORD(wp) == PIC_SWITCH) {
            p->show_original = !p->show_original;
            SetWindowTextW(h, p->show_original ? T(TR_PIC_ORIGINAL) : T(TR_PIC_RESULT)); InvalidateRect(h, NULL, TRUE);
        } else if (LOWORD(wp) == PIC_COPY) {
            if (!clip_put_image(h, image->px, image->w, image->w, image->h)) MessageBoxW(h, T(COPY_FAILED), T(TR_TRANSLATE), MB_ICONERROR);
        } else if (LOWORD(wp) == PIC_SAVE) {
            WCHAR path[MAX_PATH * 2] = {0}; RECT r; GetWindowRect(h, &r);
            if (save_dialog(path, COUNTOF(path), r.left, r.top) && !image_save(path, image->px, image->w, image->w, image->h))
                MessageBoxW(h, T(TR_PIC_SAVE_ERROR), T(TR_TRANSLATE), MB_ICONERROR);
        } else if (LOWORD(wp) == PIC_PIN) {
            if (!pin_send(image)) MessageBoxW(h, T(PIN_FAILED), T(TR_TRANSLATE), MB_ICONERROR);
        }
        return 0;
    }
    if (m == WM_DESTROY) {
        HWND owner = GetWindow(h, GW_OWNER); if (owner) SendMessageW(owner, TR_PICTURE_CLOSED, (WPARAM)h, 0);
        img_destroy(&p->original); img_destroy(&p->translated); if (p->font) DeleteObject(p->font);
        mem_free(p); SetWindowLongPtrW(h, GWLP_USERDATA, 0); return 0;
    }
    return DefWindowProcW(h, m, wp, lp);
}
HWND tr_picture_preview(HWND owner, const Img *original, const Img *translated)
{
    Preview *p = mem_alloc(sizeof *p); if (!p) return NULL;
    if (!image_copy(&p->original, original) || !image_copy(&p->translated, translated)) {
        img_destroy(&p->original); img_destroy(&p->translated); mem_free(p); return NULL;
    }
    POINT pt; GetCursorPos(&pt); p->scale = dpi_scale_at(pt);
    WNDCLASSW wc = {0}; wc.lpfnWndProc = preview_proc; wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = L"sniplite.translation.picture"; wc.hCursor = LoadCursorW(NULL, IDC_ARROW); RegisterClassW(&wc);
    HWND h = CreateWindowExW(0, wc.lpszClassName, T(TR_PIC_RESULT), WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, (int)(800*p->scale), (int)(560*p->scale), owner, NULL, wc.hInstance, p);
    if (!h) { img_destroy(&p->original); img_destroy(&p->translated); mem_free(p); return NULL; }
    const WCHAR *labels[] = {T(TR_PIC_SWITCH), T(TR_PIC_COPY), T(TR_PIC_SAVE), T(TR_PIC_PIN)};
    for (int i = 0; i < 4; i++) {
        CreateWindowExW(0, L"BUTTON", labels[i], WS_CHILD | WS_VISIBLE | WS_TABSTOP,
            0,0,0,0,h,(HMENU)(INT_PTR)(i+1),wc.hInstance,NULL);
    }
    preview_font(h, p);
    SendMessageW(h, WM_SIZE, 0, 0); ShowWindow(h, SW_SHOWNORMAL); return h;
}
