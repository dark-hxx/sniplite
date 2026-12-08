/* Real HMENU construction with synthetic pin/ruler/recorder state. */
#include "../src/common.h"
static HWND fixture_recorder;
static HWND fixture_find(const WCHAR *cls, const WCHAR *title) { return fixture_recorder; }
#define FindWindowW fixture_find
#define pin_count fixture_pin_count
#define pin_any_visible fixture_pin_visible
#define edge_ruler_visible fixture_edge_visible
#define edge_ruler_cross_visible fixture_cross_visible
#define wWinMain production_main
#include "../src/main.c"
#undef wWinMain

static int fixture_pins, fixture_record_state;
static bool fixture_visible, fixture_edge, fixture_cross;
int fixture_pin_count(void) { return fixture_pins; }
bool fixture_pin_visible(void) { return fixture_visible; }
bool fixture_edge_visible(void) { return fixture_edge; }
bool fixture_cross_visible(void) { return fixture_cross; }

static int checks, failures;
void tray_check(bool ok, const char *message)
{
    checks++;
    if (!ok) {
        DWORD n;
        failures++;
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), message, lstrlenA(message), &n, NULL);
        WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), "\r\n", 2, &n, NULL);
    }
}

static LRESULT CALLBACK fixture_proc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return m == REC_WM_STATE ? fixture_record_state : DefWindowProcW(h, m, w, l);
}
void check_record_controls(void);

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, WCHAR *cmd, int show)
{
    lang_choose(LG_ZH_CN);
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = fixture_proc;
    wc.hInstance = inst;
    wc.lpszClassName = L"sniplite.test.recorder";
    RegisterClassW(&wc);
    fixture_recorder = CreateWindowW(wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, inst, NULL);
    D.hk[HK_CAPTURE].vk = VK_F1;
    lstrcpyW(D.hk[HK_CAPTURE].text, L"F1");
    for (int pins = 0; pins < 3; pins++) {
        fixture_pins = pins != 0;
        fixture_visible = pins == 1;
        for (int state = REC_IDLE; state <= REC_ON_PAUSE; state++) {
            fixture_record_state = state;
            g_rec_busy = state != REC_IDLE;
            fixture_edge = state == REC_ON;
            fixture_cross = state == REC_ON_PAUSE;
            D.hk_disabled = pins == 2;
            HWND recorder = NULL;
            int actual = -1;
            HMENU menu = tray_build_menu(&recorder, &actual);
            tray_check(menu != NULL, "Tray menu could not be created");
            tray_check(actual == state, "Tray recorder state is incorrect");
            tray_check(GetMenuDefaultItem(menu, FALSE, 0) == TM_CAPTURE, "Capture is not the default command");
            WCHAR text[128];
            GetMenuStringW(menu, TM_CAPTURE, text, COUNTOF(text), MF_BYCOMMAND);
            tray_check(wcsstr(text, L"\tF1") != NULL, "Capture hotkey is missing");
            tray_check((GetMenuState(menu, TM_RECORD, MF_BYCOMMAND) & MF_GRAYED) == (state ? MF_GRAYED : 0),
                       "Recording entry enabled state is incorrect");
            tray_check((GetMenuState(menu, TM_REC_PAUSE, MF_BYCOMMAND) != (UINT)-1) == (state == REC_ON),
                       "Pause action does not match recorder state");
            tray_check((GetMenuState(menu, TM_REC_RESUME, MF_BYCOMMAND) != (UINT)-1) == (state == REC_ON_PAUSE),
                       "Resume action does not match recorder state");
            tray_check((GetMenuState(menu, TM_REC_END, MF_BYCOMMAND) != (UINT)-1) == (state != REC_IDLE),
                       "Stop action does not match recorder state");
            tray_check(GetMenuState(menu, TM_PRIVACY, MF_BYCOMMAND) != (UINT)-1, "Privacy capture is missing");
            HMENU rulers = GetSubMenu(menu, state ? 7 : 5);
            tray_check(rulers && GetMenuItemCount(rulers) == 3, "Fork ruler submenu is missing");
            tray_check((GetMenuState(rulers, TM_EDGE_RULER, MF_BYCOMMAND) & MF_CHECKED) == (fixture_edge ? MF_CHECKED : 0),
                       "Edge ruler checkmark is incorrect");
            tray_check((GetMenuState(rulers, TM_EDGE_CROSS, MF_BYCOMMAND) & MF_CHECKED) == (fixture_cross ? MF_CHECKED : 0),
                       "Crosshair checkmark is incorrect");
            tray_check((GetMenuState(menu, TM_TOGGLE, MF_BYCOMMAND) != (UINT)-1) == (pins != 0),
                       "Pin submenu must only exist when pins exist");
            if (pins) {
                GetMenuStringW(menu, TM_TOGGLE, text, COUNTOF(text), MF_BYCOMMAND);
                tray_check(!lstrcmpW(text, fixture_visible ? T(M_HIDE_PINS) : T(M_SHOW_PINS)),
                           "Pin show/hide caption is incorrect");
            }
            tray_check((GetMenuState(menu, TM_DISABLE_HK, MF_BYCOMMAND) & MF_CHECKED) == (D.hk_disabled ? MF_CHECKED : 0),
                       "Disable-hotkeys checkmark is incorrect");
            DestroyMenu(menu);
        }
    }
    DestroyWindow(fixture_recorder);
    fixture_recorder = NULL;
    tray_check(tray_rec_state(NULL) == REC_IDLE, "Missing recorder must be idle");
    check_record_controls();
    char result[96]; DWORD n;
    int length = wsprintfA(result, "%d checks, %d failures\r\n", checks, failures);
    WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), result, length, &n, NULL);
    return failures ? 1 : 0;
}
