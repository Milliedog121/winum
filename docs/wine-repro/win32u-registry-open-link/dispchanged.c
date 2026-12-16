/* Ask win32u to rebuild the display device list (what winex11 does on RandR changes). */
#include <windows.h>
#include <stdio.h>
ULONG_PTR WINAPI NtUserCallNoParam( ULONG code );
int wmain(int argc, WCHAR **argv)
{
    ULONG code = (ULONG)_wtoi(argv[1]);   /* NtUserCallNoParam_DisplayModeChanged, from include/ntuser.h */
    printf("desktop %p, monitors %d\n", GetDesktopWindow(), GetSystemMetrics(SM_CMONITORS));
    NtUserCallNoParam( code );
    printf("NtUserCallNoParam(%lu) done\n", code);
    return 0;
}
