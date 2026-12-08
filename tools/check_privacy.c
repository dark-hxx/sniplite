/* Synthetic chat layout, no desktop capture, OCR files or personal data. */
#include "privacy.h"
#include "draw.h"

static bool covered(const PrivacyMasks *masks, int n, RECT target)
{
    for (int i = 0; i < n; ++i) {
        RECT overlap = rect_isect(masks->rect[i], target);
        if (rect_eq(&overlap, &target)) return true;
    }
    return false;
}

int wmain(int argc, WCHAR **argv)
{
    enum { W = 480, H = 160 };
    static uint32_t pixels[W * H];
    static PrivacyMasks masks;
    Img im = {.px = pixels, .w = W, .h = H};
    Surf s = surf_img(&im, 0, 0);
    RECT left = {8, 8, 48, 48}, right = {432, 90, 472, 130};
    RECT nick = {58, 11, 82, 22}, ordinary = {66, 37, 112, 49}, phone = {300, 102, 410, 117};
    OcrLine lines[] = {{.rc = ordinary, .len = 2}, {.rc = phone, .text = 2, .len = 11}};
    OcrOut ocr = {.line = lines, .n = 2, .chars = {.p = L"你好10000000000"}};
    for (int dark = 0; dark <= 1; ++dark) {
        d_fill(&s, s.clip, dark ? 0x202020 : 0xf1f1f1);
        d_fill(&s, left, 0xa68535);
        d_fill(&s, nick, 0x999999);
        d_fill(&s, (RECT){58, 30, 125, 60}, dark ? 0x353535 : 0xffffff);
        d_fill(&s, ordinary, 0x646464);
        d_fill(&s, right, 0x479591);
        d_fill(&s, (RECT){280, 90, 423, 130}, 0x699aff);
        d_fill(&s, phone, 0xffffff);
        int n = privacy_detect(&im, &ocr, true, &masks);
        if (n != 4 || !covered(&masks, n, left) || !covered(&masks, n, right) ||
            !covered(&masks, n, nick) || !covered(&masks, n, phone) || covered(&masks, n, ordinary))
            return 1;
    }
    d_fill(&s, s.clip, 0xf1f1f1);
    ocr.n = 1;
    if (privacy_detect(&im, &ocr, true, &masks) != 0) return 2;
    WCHAR text[] = L"HTTPS://example.org/@test/123456 手机号是12345678901。你好";
    WCHAR centers[COUNTOF(text)];
    int len = COUNTOF(text) - 1, width = 8;
    for (int i = 0; i < len; ++i) centers[i] = (WCHAR)((2*i+1)*65535/(2*len));
    lines[0] = (OcrLine){.rc = {10, 30, 10+len*width, 46}, .len = len};
    ocr.chars = (Str){.p = text, .n = len};
    ocr.centers = (Str){.p = centers, .n = len};
    int at = (int)(wcsstr(text, L"12345678901") - text);
    if (privacy_detect(&im, &ocr, false, &masks) != 1 ||
        masks.rect[0].left < 10+at*width-2 || masks.rect[0].left > 10+at*width+1 ||
        masks.rect[0].right < 10+(at+11)*width-1 || masks.rect[0].right > 10+(at+11)*width+2) return 3;
    if (privacy_detect(&im, &ocr, true, &masks) != 1 || !covered(&masks, 1, lines[0].rc)) return 4;
    lines[0].len = (int)(wcschr(text, L' ') - text);
    for (int mode = 0; mode < 2; ++mode)
        if (privacy_detect(&im, &ocr, mode != 0, &masks) != 0) return 5;
    return 0;
}
