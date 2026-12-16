/* Print what the different monitor APIs report: monitors.exe */
#define COBJMACROS
#include <windows.h>
#include <d3d9.h>
#include <stdio.h>
static BOOL CALLBACK mon(HMONITOR h, HDC hdc, LPRECT r, LPARAM lp)
{
    MONITORINFOEXW mi = {sizeof(mi)};
    GetMonitorInfoW(h, (MONITORINFO *)&mi);
    printf("  monitor %p %ls (%ld,%ld)-(%ld,%ld) flags %lx\n", h, mi.szDevice, mi.rcMonitor.left, mi.rcMonitor.top,
           mi.rcMonitor.right, mi.rcMonitor.bottom, mi.dwFlags);
    (*(int *)lp)++;
    return TRUE;
}
int wmain(void)
{
    DISPLAY_DEVICEW dd = {sizeof(dd)};
    IDirect3D9 *d3d;
    int n = 0, i;
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    printf("SM_CMONITORS %d, virtual screen %dx%d at %d,%d\n", GetSystemMetrics(SM_CMONITORS),
           GetSystemMetrics(SM_CXVIRTUALSCREEN), GetSystemMetrics(SM_CYVIRTUALSCREEN),
           GetSystemMetrics(SM_XVIRTUALSCREEN), GetSystemMetrics(SM_YVIRTUALSCREEN));
    EnumDisplayMonitors(NULL, NULL, mon, (LPARAM)&n);
    printf("EnumDisplayMonitors: %d\n", n);
    for (i = 0; EnumDisplayDevicesW(NULL, i, &dd, 0); i++)
        printf("  device %ls \"%ls\" flags %lx\n", dd.DeviceName, dd.DeviceString, dd.StateFlags);
    if ((d3d = Direct3DCreate9(D3D_SDK_VERSION)))
    {
        UINT c = IDirect3D9_GetAdapterCount(d3d), a;
        printf("D3D9 adapters: %u\n", c);
        for (a = 0; a < c; a++)
        {
            D3DADAPTER_IDENTIFIER9 id;
            IDirect3D9_GetAdapterIdentifier(d3d, a, 0, &id);
            printf("  adapter %u %s monitor %p\n", a, id.DeviceName, IDirect3D9_GetAdapterMonitor(d3d, a));
        }
        IDirect3D9_Release(d3d);
    }
    return 0;
}
