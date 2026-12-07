#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>

/* ignorar inputs repetidos despues de */
#define DEBOUNCE_MS 45.0

static HHOOK         g_hook = NULL;
static LARGE_INTEGER g_freq;
static LONGLONG      g_last_press[256] = {0};
static BOOL          g_key_down[256]   = {FALSE};

static double elapsed_ms(LONGLONG start, LONGLONG end)
{
    return (double)(end - start) * 1000.0 / (double)g_freq.QuadPart;
}

/* hook */

static LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION) {
        const KBDLLHOOKSTRUCT *kb = (const KBDLLHOOKSTRUCT *)lParam;

        /* ignorar macros / inputs virtuales */
        if ((kb->flags & LLKHF_INJECTED) == 0 && kb->vkCode < 256) {
            DWORD vk = kb->vkCode;

            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                /* auto repeat del os cuando se presiona la tecla por mas tiempo */
                if (!g_key_down[vk]) {
                    LARGE_INTEGER now;
                    QueryPerformanceCounter(&now);

                    if (g_last_press[vk] != 0 &&
                        elapsed_ms(g_last_press[vk], now.QuadPart) < DEBOUNCE_MS) {
                        return 1;
                    }

                    g_last_press[vk] = now.QuadPart;
                    g_key_down[vk]   = TRUE;
                }
            } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                g_key_down[vk] = FALSE;
            }
        }
    }

    return CallNextHookEx(g_hook, nCode, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    /* single instance */
    HANDLE single_instance = CreateMutexW(NULL, TRUE, L"Local\\AntiStutter_SingleInstance");
    if (single_instance == NULL || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (single_instance)
            CloseHandle(single_instance);
        return 0;
    }

    QueryPerformanceFrequency(&g_freq);

    g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, GetModuleHandleW(NULL), 0);
    if (g_hook == NULL) {
        CloseHandle(single_instance);
        return 1;
    }

    /* ciclo mensaje standard */
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnhookWindowsHookEx(g_hook);
    CloseHandle(single_instance);
    return 0;
}
