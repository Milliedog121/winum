/* Print where Wine's per-output registry links point (Hardware Profiles ...\Control\Video\{gpu}\NNNN). */
#include <windows.h>
#include <stdio.h>
#define ARRAY_SIZE(a) (sizeof(a)/sizeof((a)[0]))
int wmain(void)
{
    static const WCHAR base[] = L"System\\CurrentControlSet\\Hardware Profiles\\Current\\System\\CurrentControlSet\\Control\\Video";
    WCHAR gpu[64], path[512], target[512];
    HKEY video, key;
    DWORD i, j, len, type;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, base, 0, KEY_READ, &video)) { printf("no video key\n"); return 1; }
    for (i = 0; len = ARRAY_SIZE(gpu), !RegEnumKeyExW(video, i, gpu, &len, NULL, NULL, NULL, NULL); i++)
        for (j = 0; j < 8; j++)
        {
            swprintf(path, ARRAY_SIZE(path), L"%s\\%s\\%04x", base, gpu, j);
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, path, REG_OPTION_OPEN_LINK, KEY_READ, &key)) break;
            len = sizeof(target); target[0] = 0;
            if (!RegQueryValueExW(key, L"SymbolicLinkValue", NULL, &type, (BYTE *)target, &len)) target[len / sizeof(WCHAR)] = 0;
            printf("%04lx -> %ls\n", j, wcsrchr(target, '\\') ? wcsrchr(target, '\\') + 1 : target);
            RegCloseKey(key);
        }
    return 0;
}
