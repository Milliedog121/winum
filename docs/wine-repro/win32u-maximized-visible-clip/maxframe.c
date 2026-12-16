/* A custom-frame window (client reaches into the title area, like Inventor) shown maximized.
 * maxframe.exe [seconds] - prints its window rect and stays for the given time. */
#include <windows.h>
#include <stdio.h>
static LRESULT CALLBACK proc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    if (m == WM_NCCALCSIZE && w)
    {
        NCCALCSIZE_PARAMS *p = (NCCALCSIZE_PARAMS *)l;
        int f = GetSystemMetricsForDpi(SM_CXSIZEFRAME, GetDpiForWindow(h));
        p->rgrc[0].left += f; p->rgrc[0].right -= f; p->rgrc[0].bottom -= f; p->rgrc[0].top += f / 2;
        return 0;
    }
    if (m == WM_PAINT) { PAINTSTRUCT ps; BeginPaint(h, &ps); FillRect(ps.hdc, &ps.rcPaint, GetStockObject(GRAY_BRUSH)); EndPaint(h, &ps); return 0; }
    return DefWindowProcW(h, m, w, l);
}
int wmain(int argc, WCHAR **argv)
{
    WNDCLASSW c = {0}; HWND h; RECT r; MSG msg; DWORD end;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    c.lpfnWndProc = proc; c.hInstance = GetModuleHandleW(NULL); c.lpszClassName = L"maxframe"; RegisterClassW(&c);
    h = CreateWindowW(L"maxframe", L"Claude test - closes by itself", WS_OVERLAPPEDWINDOW, 100, 100, 800, 600, 0, 0, c.hInstance, NULL);
    ShowWindow(h, SW_SHOWMAXIMIZED);
    if (argc > 2)   /* like an app that places its maximized window itself, borders included */
    {
        MONITORINFO mi = {sizeof(mi)};
        int f = GetSystemMetricsForDpi(SM_CXSIZEFRAME, GetDpiForWindow(h));
        GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi);
        SetWindowPos(h, NULL, mi.rcWork.left - f, mi.rcWork.top - f, mi.rcWork.right - mi.rcWork.left + 2 * f,
                     mi.rcWork.bottom - mi.rcWork.top + 2 * f, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    end = GetTickCount() + 1000 * (argc > 1 ? _wtoi(argv[1]) : 5);
    while ((int)(end - GetTickCount()) > 0)
    {
        while (PeekMessageW(&msg, 0, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT);
    }
    if (argc > 2 && !wcscmp(argv[2], L"restore"))
    {
        ShowWindow(h, SW_RESTORE);
        end = GetTickCount() + 1500;
        while ((int)(end - GetTickCount()) > 0)
        {
            while (PeekMessageW(&msg, 0, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
            MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT);
        }
    }
    GetWindowRect(h, &r);
    printf("window (%ld,%ld)-(%ld,%ld) zoomed %d\n", r.left, r.top, r.right, r.bottom, IsZoomed(h));
    return 0;
}
