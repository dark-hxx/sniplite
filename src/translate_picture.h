#pragma once
#include "translate.h"
#include "ocr.h"
#define TR_PICTURE_CLOSED (WM_APP + 71) /* preview -> owning translation view */
typedef struct {
    LONG refs;
    Img original;
    OcrOut layout;
} TrPicture;
TrPicture *tr_picture_create(const Img *image, const OcrOut *layout);
void tr_picture_release(TrPicture *picture);
void tr_picture_run(TrPicture *picture, const TrService *service, const WCHAR *source,
                    const WCHAR *target, HANDLE cancel, TrResult *result, Img *image);
HWND tr_picture_preview(HWND owner, const Img *original, const Img *translated);
HWND translate_picture(HWND owner, const Img *image, const OcrOut *layout, bool start);
