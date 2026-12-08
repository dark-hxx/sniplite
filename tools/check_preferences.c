/* Exercise the real preferences controls against an isolated INI. The daemon lookup
 * only returns the test receiver, so checks and --preview never touch a user's instance. */
#define ipc_find preferences_test_daemon
#define ipc_find_dialog preferences_test_dialog
#include "../src/settings.c"

static HWND test_daemon;
HWND preferences_test_daemon(void) { return test_daemon; }
HWND preferences_test_dialog(const WCHAR *mark) { return NULL; }
HRESULT com_create(const CLSID *cls, const IID *iid, void **out) { *out = NULL; return E_NOTIMPL; }
/* Translation settings can create a test window, but this check never writes the clipboard. */
bool clip_put_text(HWND owner, const WCHAR *text) { return false; }

bool clip_put_image(HWND owner, const uint32_t *px, int stride, int w, int h) { return false; }
bool image_save(const WCHAR *path, const uint32_t *px, int stride, int w, int h) { return false; }
bool save_dialog(WCHAR *path, int cap, int x, int y) { return false; }
bool pin_init(HINSTANCE inst, HWND daemon) { return true; }
bool pin_add(Img *image, int x, int y, bool cursor) { img_destroy(image); return false; }
bool pin_send(const Img *image) { return false; }
int pin_count(void) { return 0; }

static int checks, failures;
static void check(bool ok, const char *message)
{
    checks++;
    if (!ok) {
        DWORD n;
        failures++;
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), message, (DWORD)lstrlenA(message), &n, NULL);
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), "\r\n", 2, &n, NULL);
    }
}

static void pump(void)
{
    MSG message;
    while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}

static void choose(int page, int id, int value)
{
    select_page(page);
    HWND control = GetDlgItem(S.page[page], id);
    SendMessageW(control, CB_SETCURSEL, value, 0);
    page_command(S.page[page], id, CBN_SELCHANGE, control);
}

static void click(int page, int id)
{
    select_page(page);
    SendDlgItemMessageW(S.page[page], id, BM_CLICK, 0, 0);
}

static void check_toolbar(void)
{
    select_page(PG_CAPTURE);
    HWND page = S.page[PG_CAPTURE], list = GetDlgItem(page, PREF_TOOL_PICK);
    check(SendMessageW(list, CB_GETCOUNT, 0, 0) == T_LAST, "Annotation list is incomplete");
    choose(PG_CAPTURE, PREF_TOOL_PICK, 1); /* ellipse */
    click(PG_CAPTURE, PREF_TOOL_ENABLED);
    click(PG_CAPTURE, PREF_TOOL_UP);
    Config disk;
    config_load(&disk);
    check(disk.toolbar.order[0] == T_ELLIPSE && disk.toolbar.order[1] == T_RECT &&
          !(disk.toolbar.enabled & (1u << T_ELLIPSE)), "Disabled tool lost its order or enabled state on disk");
    check(!IsWindowEnabled(GetDlgItem(page, PREF_TOOL_UP)) && SendMessageW(list, CB_GETCURSEL, 0, 0) == 0 &&
          IsDlgButtonChecked(page, PREF_TOOL_ENABLED) == BST_UNCHECKED, "Selection did not follow the moved tool");
    choose(PG_CAPTURE, PREF_TOOL_PICK, T_LAST - 1);
    check(!IsWindowEnabled(GetDlgItem(page, PREF_TOOL_DOWN)), "Last tool can move past the list");
    for (int i = 1; i < T_LAST; i++) {
        choose(PG_CAPTURE, PREF_TOOL_PICK, i);
        click(PG_CAPTURE, PREF_TOOL_ENABLED);
    }
    config_load(&disk);
    check(!disk.toolbar.enabled, "All annotation tools can be disabled");
    choose(PG_CAPTURE, PREF_TOOL_PICK, 0);
    click(PG_CAPTURE, PREF_TOOL_ENABLED);
    click(PG_CAPTURE, PREF_TOOL_DOWN);
    config_load(&disk);
    check(disk.toolbar.enabled == (1u << T_ELLIPSE) && disk.toolbar.order[1] == T_ELLIPSE,
          "Re-enabling or moving a tool changed another tool");
    click(PG_CAPTURE, IDC_DEFAULTS);
    ToolbarLayout restored = S.cfg.toolbar;
    config_load(&disk);
    unsigned all = (1u << T_COUNT) - 2;
    bool ordered = true;
    for (int i = 0; i < T_LAST; i++)
        ordered = ordered && disk.toolbar.order[i] == i + T_RECT;
    check(ordered && disk.toolbar.enabled == all && restored.enabled == all, "Capture reset missed toolbar defaults");

    WCHAR path[MAX_PATH];
    config_path(path, COUNTOF(path));
    WritePrivateProfileStringW(L"sniplite", L"toolbar_tools", NULL, path);
    config_load(&disk);
    check(disk.toolbar.enabled == restored.enabled && !memcmp(disk.toolbar.order, restored.order, sizeof restored.order),
          "Legacy INI changed the default toolbar");
    WritePrivateProfileStringW(L"sniplite", L"toolbar_tools", L"-pen,unknown,ellipse,pen", path);
    config_load(&disk);
    check(disk.toolbar.order[0] == T_PEN && disk.toolbar.order[1] == T_ELLIPSE &&
          disk.toolbar.order[2] == T_RECT && disk.toolbar.order[T_LAST - 1] == T_LENS &&
          disk.toolbar.enabled == (all & ~(1u << T_PEN)), "Partial or repeated toolbar entries corrupted the order");
    config_save(&S.cfg);
}

/* Hold the receiver outside its message loop until the actual switch has returned.
 * The timeout lets a regressed synchronous call finish and report the failure. */
static HANDLE daemon_ready, allow_reload;
static bool daemon_open_capture;
static ToolbarLayout daemon_toolbar;
static LRESULT CALLBACK test_daemon_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_APP_PREFERENCES && wp == SETTINGS_TOOLBAR)
        return settings_read_toolbar(&daemon_toolbar, (uint64_t)lp);
    if (m == WM_APP_PREFERENCES && wp == IDC_OPEN_CAPTURE) {
        Config cfg;
        daemon_open_capture = lp && config_load(&cfg) && cfg.open_capture;
        return 1; /* first key registered */
    }
    return DefWindowProcW(h, m, wp, lp);
}

static DWORD WINAPI slow_daemon(void *unused)
{
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = test_daemon_proc;
    wc.hInstance = S.inst;
    wc.lpszClassName = L"sniplite.test.preferences";
    RegisterClassW(&wc);
    test_daemon = CreateWindowW(wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, S.inst, NULL);
    SetEvent(daemon_ready);
    if (!test_daemon)
        return 1;
    WaitForSingleObject(allow_reload, 5000);
    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0)
        DispatchMessageW(&m);
    DestroyWindow(test_daemon);
    return 0;
}

static void check_switch_latency(void)
{
    daemon_ready = CreateEventW(NULL, TRUE, FALSE, NULL);
    allow_reload = CreateEventW(NULL, TRUE, FALSE, NULL);
    HANDLE thread = CreateThread(NULL, 0, slow_daemon, NULL, 0, NULL);
    if (thread && WaitForSingleObject(daemon_ready, 5000) == WAIT_OBJECT_0 && test_daemon) {
        S.state[HK_CAPTURE] = 2;
        double start = now_ms();
        click(PG_GENERAL, IDC_OPEN_CAPTURE);
        double elapsed = now_ms() - start;
        choose(PG_CAPTURE, PREF_TOOL_PICK, 1);
        double toolbar_start = now_ms();
        click(PG_CAPTURE, PREF_TOOL_UP);
        click(PG_CAPTURE, PREF_TOOL_ENABLED);
        check(now_ms() - toolbar_start < 1000, "Toolbar edits waited for the busy daemon");
        SetEvent(allow_reload);
        check(elapsed < 1000, "Switch waited for the busy daemon");
        double deadline = now_ms() + 5000;
        while (S.state[HK_CAPTURE] != 1 && now_ms() < deadline) {
            MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT);
            pump();
        }
        check(S.state[HK_CAPTURE] == 1, "Hotkey state did not reach preferences after reload");
        char timing[80];
        int length = wsprintfA(timing, "Busy-daemon switch click: %d ms\r\n", (int)elapsed);
        DWORD written;
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), timing, length, &written, NULL);
    } else {
        check(false, "Could not create the isolated daemon");
    }
    if (thread) {
        SetEvent(allow_reload);
        PostThreadMessageW(GetThreadId(thread), WM_QUIT, 0, 0);
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    check(daemon_toolbar.order[0] == T_ELLIPSE && daemon_toolbar.enabled == S.cfg.toolbar.enabled &&
          !(daemon_toolbar.enabled & (1u << T_ELLIPSE)), "Daemon missed the saved toolbar edits");
    check(daemon_open_capture, "Daemon did not read the saved switch");
    test_daemon = NULL;
    click(PG_CAPTURE, PREF_TOOL_ENABLED); /* restore the ellipse and its original position */
    click(PG_CAPTURE, PREF_TOOL_DOWN);
    CloseHandle(daemon_ready);
    CloseHandle(allow_reload);
}

static void check_layout(int page, int width)
{
    int height = compose_page(page, width, false);
    bool inside = true, text_fits = true;
    for (HWND h = GetWindow(S.page[page], GW_CHILD); h; h = GetWindow(h, GW_HWNDNEXT)) {
        if (!(GetWindowLongPtrW(h, GWL_STYLE) & WS_VISIBLE)) continue;
        RECT r;
        GetWindowRect(h, &r);
        MapWindowPoints(NULL, S.page[page], (POINT *)&r, 2);
        inside = inside && r.left >= 0 && r.right <= width && r.top >= 0 && r.bottom <= height;
        WCHAR cls[32], text[1024];
        GetClassNameW(h, cls, COUNTOF(cls));
        GetWindowTextW(h, text, COUNTOF(text));
        if (!lstrcmpW(cls, L"Static") && *text && GetDlgCtrlID(h) != IDC_INI_PATH &&
            GetDlgCtrlID(h) != IDC_SAVE_LABEL) {
            HDC dc = GetDC(h);
            HGDIOBJ font = SelectObject(dc, (HGDIOBJ)SendMessageW(h, WM_GETFONT, 0, 0));
            RECT fit = {0, 0, r.right - r.left, 0};
            DrawTextW(dc, text, -1, &fit, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
            if (fit.bottom > r.bottom - r.top) {
                char detail[128]; DWORD n;
                int len = wsprintfA(detail, "Text overflow: lang=%d page=%d control=%d width=%d need=%ld have=%ld\r\n",
                                    lang_choice(), page, GetDlgCtrlID(h), width, fit.bottom, r.bottom - r.top);
                WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), detail, len, &n, NULL);
                text_fits = false;
            }
            SelectObject(dc, font);
            ReleaseDC(h, dc);
        }
    }
    check(inside, "A preferences control extends outside its page");
    check(text_fits, "A localized static label is clipped vertically");
}

static void render_window(HWND window, const WCHAR *name)
{
    RECT bounds;
    GetWindowRect(window, &bounds);
    int width = bounds.right - bounds.left, height = bounds.bottom - bounds.top;
    BITMAPINFO info = {0};
    info.bmiHeader = (BITMAPINFOHEADER){sizeof(BITMAPINFOHEADER), width, height, 1, 32, BI_RGB};
    HDC dc = CreateCompatibleDC(NULL);
    void *pixels = NULL;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, NULL, 0);
    HGDIOBJ old = SelectObject(dc, bitmap);
    ShowWindow(window, SW_SHOWNOACTIVATE);
    UpdateWindow(window);
    PrintWindow(window, dc, 2 /* PW_RENDERFULLCONTENT */);
    GdiFlush();
    WCHAR path[MAX_PATH];
    GetModuleFileNameW(NULL, path, COUNTOF(path));
    WCHAR *file = wcsrchr(path, L'\\');
    lstrcpyW(file + 1, name);
    DWORD bytes = width * height * 4, written;
    BITMAPFILEHEADER header = {0x4D42, sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + bytes,
                               0, 0, sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER)};
    HANDLE output = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    WriteFile(output, &header, sizeof header, &written, NULL);
    WriteFile(output, &info.bmiHeader, sizeof info.bmiHeader, &written, NULL);
    WriteFile(output, pixels, bytes, &written, NULL);
    CloseHandle(output);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
}

/* The alert is modal: render it from inside its own loop, then answer it. */
static const WCHAR *alert_file;
static void CALLBACK render_alert(HWND window, UINT message, UINT_PTR id, DWORD time)
{
    KillTimer(NULL, id);
    HWND shown = FindWindowW(PREF_ALERT_CLASS, NULL);
    if (shown)
        render_window(shown, alert_file);
    alert.result = IDOK;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, WCHAR *cmd, int show)
{
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    lang_choose(LG_ZH_CN);
    if (wcsstr(GetCommandLineW(), L"--preview"))
        return settings_main(inst, NULL);
    helper_init(inst);
    if (wcsstr(GetCommandLineW(), L"--render")) {
        S.portable = false; /* the installed pages show every control */
        for (int theme = THEME_LIGHT; theme <= THEME_DARK; theme++) {
            config_defaults(&S.cfg);
            S.cfg.theme = theme;
            S.saved = S.cfg;
            HWND window = lang_dialog_create(inst, IDD_SETTINGS, NULL, main_proc);
            KillTimer(window, PREF_PREPARE_TIMER);
            static const WCHAR *const names[PG_COUNT] = {
                [PG_GENERAL] = L"general", [PG_CAPTURE] = L"capture", [PG_PIN] = L"pin",
                [PG_RECORD] = L"record",   [PG_PICKER] = L"picker",   [PG_OCR] = L"ocr",
                [PG_TRANSLATE] = L"translate", [PG_HOTKEYS] = L"hotkeys", [PG_UPDATE] = L"update",
                [PG_ABOUT] = L"about"};
            for (int page = 0; page < PG_COUNT; page++) {
                WCHAR file[64];
                select_page(page);
                wsprintfW(file, L"%s-%s.bmp", names[page], theme == THEME_LIGHT ? L"light" : L"dark");
                render_window(window, file);
            }
            const WCHAR *mode = theme == THEME_LIGHT ? L"light" : L"dark";
            WCHAR file[64];
            select_page(PG_GENERAL);
            show_tip(GetDlgItem(S.page[PG_GENERAL], PREF_HELP + S_G_OPEN_CAPTURE_NOTE), g_tr[S_G_OPEN_CAPTURE_NOTE], false);
            wsprintfW(file, L"tip-%s.bmp", mode);
            if (tip_anchor)
                render_window(pref_tip, file);
            hide_tip();
            static WCHAR alert_name[64];
            wsprintfW(alert_name, L"alert-%s.bmp", mode);
            alert_file = alert_name;
            SetTimer(NULL, 0, 50, render_alert);
            pref_alert(T(U_CONFIRM), true);
            DestroyWindow(window);
            pump();
        }
        return 0;
    }
    WCHAR ini[MAX_PATH], stale[MAX_PATH];
    config_path(ini, COUNTOF(ini));
    lstrcpyW(stale, ini);
    wsprintfW(wcsrchr(stale, L'\\') + 1, L"%08lX.tmp", GetCurrentProcessId() ^ 1u);
    HANDLE leftover = CreateFileW(stale, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    check(leftover != INVALID_HANDLE_VALUE, "Could not reserve a stale temporary filename");
    check(config_save(&S.cfg), "A stale temporary filename blocked saving");
    if (leftover != INVALID_HANDLE_VALUE) {
        CloseHandle(leftover);
        check(DeleteFileW(stale), "Save displaced the stale temporary file");
    }
    for (int variant = 0; variant < 2; variant++) {
    S.portable = variant == 0;
    for (int language = 0; language < LG_COUNT; language++) {
        lang_choose(language);
        for (int theme = THEME_LIGHT; theme <= THEME_DARK; theme++) {
            config_defaults(&S.cfg);
            S.cfg.theme = theme;
            S.saved = S.cfg;
            config_save(&S.cfg);
            S.start_page = PG_GENERAL;
            HWND window = lang_dialog_create(inst, IDD_SETTINGS, NULL, main_proc);
            check(window != NULL, "Preferences dialog creation failed");
            if (!window) return 1;
            KillTimer(window, PREF_PREPARE_TIMER);
            for (int page = 0; page < PG_COUNT; page++) {
                select_page(page);
                check(S.active_page == page && S.page[page], "Page navigation failed");
                for (int k = 0; k < PG_COUNT; k++)
                    if (S.page[k])
                        check(((GetWindowLongPtrW(S.page[k], GWL_STYLE) & WS_VISIBLE) != 0) == (k == page),
                              "Inactive page remains visible");
                const int widths[] = {360, 620, 900};
                for (int k = 0; k < COUNTOF(widths); k++)
                    check_layout(page, dip(window, widths[k]));
            }
            DestroyWindow(window);
            pump();
        }
    }
    }
    lang_choose(LG_ZH_CN);
    config_defaults(&S.cfg);
    S.saved = S.cfg;
    config_save(&S.cfg);
    HWND window = lang_dialog_create(inst, IDD_SETTINGS, NULL, main_proc);
    KillTimer(window, PREF_PREPARE_TIMER);
    check_toolbar();
    HWND privacy_mode = GetDlgItem(S.page[PG_CAPTURE], PREF_PRIVACY_MODE);
    check(SendMessageW(privacy_mode, CB_GETCOUNT, 0, 0) == 2 &&
          SendMessageW(privacy_mode, CB_GETCURSEL, 0, 0) == 0, "Privacy mode should default to keywords");
    choose(PG_CAPTURE, PREF_PRIVACY_MODE, 1);
    Config privacy_cfg;
    config_load(&privacy_cfg);
    check(privacy_cfg.privacy_whole_line == 1, "Whole-line privacy setting was not saved");
    click(PG_CAPTURE, IDC_DEFAULTS);
    config_load(&privacy_cfg);
    check(!privacy_cfg.privacy_whole_line && SendMessageW(privacy_mode, CB_GETCURSEL, 0, 0) == 0,
          "Capture defaults should restore keyword privacy mode");
    check_switch_latency();
    choose(PG_RECORD, PREF_REC_FORMAT, REC_FMT_GIF);
    check(!IsWindowEnabled(GetDlgItem(S.page[PG_RECORD], PREF_AUDIO)), "GIF must disable audio selection");
    choose(PG_RECORD, PREF_FPS, 3);
    click(PG_RECORD, PREF_CURSOR);
    Config disk;
    config_load(&disk);
    check(disk.rec_format == REC_FMT_GIF && disk.rec_fps == 60 && disk.rec_cursor == S.cfg.rec_cursor,
          "Recording controls did not persist to the existing configuration");
    choose(PG_RECORD, PREF_REC_FORMAT, REC_FMT_MP4);
    choose(PG_RECORD, PREF_AUDIO, REC_AUD_BOTH);
    check(IsWindowEnabled(GetDlgItem(S.page[PG_RECORD], PREF_AUDIO)), "MP4 must enable audio selection");
    config_load(&disk);
    check(disk.rec_audio == REC_AUD_BOTH, "Audio choice was not saved");
    click(PG_RECORD, PREF_CUSTOM);
    check(S.custom && (GetWindowLongPtrW(GetDlgItem(S.page[PG_RECORD], IDC_REC_DIR), GWL_STYLE) & WS_VISIBLE),
          "Custom recording directory did not become editable");
    SetDlgItemTextW(S.page[PG_RECORD], IDC_REC_DIR, L"Z:\\sniplite-missing-test-folder");
    click(PG_RECORD, PREF_REC_APPLY);
    check(!*S.cfg.rec_dir, "Invalid recording folder was accepted");
    click(PG_RECORD, PREF_FOLLOW);
    check(!S.custom && !*S.cfg.rec_dir, "Following screenshot folder did not clear recording override");
    click(PG_PICKER, PREF_PICK_FMT + 60);
    config_load(&disk);
    check(!disk.color_hex, "Picker RGB choice was not saved");
    config_set_rec(REC_FMT_GIF, 15, 3, false, true, REC_AUD_MIC);
    choose(PG_GENERAL, IDC_THEME, THEME_DARK);
    config_load(&disk);
    check(disk.rec_format == REC_FMT_GIF && disk.rec_fps == 15 && disk.rec_audio == REC_AUD_MIC,
          "Preferences overwrote recording helper changes");
    SendMessageW(window, WM_ACTIVATE, WA_ACTIVE, 0);
    check(SendDlgItemMessageW(S.page[PG_RECORD], PREF_FPS, CB_GETCURSEL, 0, 0) == 1,
          "Recording controls did not refresh after another helper changed the settings");
    click(PG_RECORD, IDC_DEFAULTS);
    Config defaults;
    config_defaults(&defaults);
    config_load(&disk);
    check(disk.rec_format == defaults.rec_format && disk.rec_fps == defaults.rec_fps &&
          disk.rec_audio == defaults.rec_audio && disk.theme == THEME_DARK,
          "Recording reset changed other pages or missed recording defaults");
    select_page(PG_HOTKEYS);
    SCROLLINFO info;
    check(scroll_info(SB_VERT, &info), "Hotkeys page has no vertical scrolling");
    scroll_request(SB_VERT, SB_BOTTOM);
    check(S.scroll[SB_VERT] > 0, "Scroll to bottom did not move the page");
    select_page(PG_GENERAL);
    check(S.scroll[SB_VERT] == 0, "Navigation did not reset scroll position");
    HANDLE locked = CreateFileW(ini, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    check(locked != INVALID_HANDLE_VALUE, "Could not lock the test INI for save-failure checks");
    choose(PG_CAPTURE, PREF_TOOL_PICK, 1);
    click(PG_CAPTURE, PREF_TOOL_ENABLED);
    pump();
    check((S.cfg.toolbar.enabled & (1u << T_ELLIPSE)) != 0, "Failed save disabled an annotation tool");
    choose(PG_CAPTURE, PREF_TOOL_PICK, 1);
    check(IsDlgButtonChecked(S.page[PG_CAPTURE], PREF_TOOL_ENABLED) == BST_CHECKED,
          "Failed save did not restore the toolbar switch");
    choose(PG_GENERAL, IDC_THEME, THEME_LIGHT);
    pump();
    check(S.cfg.theme == THEME_DARK && S.saved.theme == THEME_DARK,
          "Failed save did not restore the last saved setting");
    set_language(LG_EN);
    pump();
    check(lang_choice() == LG_ZH_CN && !S.reopen, "Failed language save changed the active language");
    if (locked != INVALID_HANDLE_VALUE) CloseHandle(locked);
    DWORD attributes = GetFileAttributesW(ini);
    check(SetFileAttributesW(ini, attributes | FILE_ATTRIBUTE_READONLY), "Could not make the test INI read-only");
    bool previous = S.cfg.open_capture;
    click(PG_GENERAL, IDC_OPEN_CAPTURE);
    pump();
    check((IsDlgButtonChecked(S.page[PG_GENERAL], IDC_OPEN_CAPTURE) == BST_CHECKED) == previous &&
          S.cfg.open_capture == previous && S.saved.open_capture == previous && config_load(&disk) && disk.open_capture == previous,
          "Clicking a read-only switch did not roll back the control and preserve the INI");
    check(SetFileAttributesW(ini, attributes), "Could not restore test INI attributes");
    DestroyWindow(window);
    pump();
    char result[96]; DWORD n;
    int length = wsprintfA(result, "%d checks, %d failures\r\n", checks, failures);
    WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), result, length, &n, NULL);
    return failures ? 1 : 0;
}
