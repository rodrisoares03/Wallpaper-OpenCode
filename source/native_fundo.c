#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#define COBJMACROS
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <shellapi.h>
#include <objidl.h>
#include <gdiplus.h>
#include <wincodec.h>
#include <tlhelp32.h>
#include <wininet.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <math.h>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "shell32.lib")

/* Versao embutida. Coloque aqui o seu repositorio GitHub (usuario/repo) para
   atualizacao automatica, ou defina a variavel OPENCODE_WALLPAPER_REPO. */
#define APP_VERSION L"1.0.0"
#ifndef UPDATE_REPO
#define UPDATE_REPO L"rodrisoares03/Wallpaper-OpenCode"
#endif

#define W 1180
#define H 760

#define C_BG      (g_themeDark ? 0x10131A : 0xF2F4F7)
#define C_BAR     (g_themeDark ? 0x171B24 : 0xFFFFFF)
#define C_SURF    (g_themeDark ? 0x1C212B : 0xFFFFFF)
#define C_HOVER   (g_themeDark ? 0x282E3A : 0xE9EDF2)
#define C_BORDER  (g_themeDark ? 0x343B49 : 0xD9DEE7)
#define C_TEXT    (g_themeDark ? 0xE7EAF0 : 0x202735)
#define C_MUTED   (g_themeDark ? 0x9AA4B4 : 0x697586)
#define C_ACCENT  ((ARGB)(g_accentReady ? g_accent : 0xFF6457E8))
#define C_CYAN    (g_themeDark ? 0x8CCFD2 : 0x327A85)
#define C_GOOD    0x1AA778
#define C_BAD     0xD9545D

static const CLSID CLSID_PNG  = {0x557CF406,0x1A04,0x11D3,{0x9A,0x73,0x00,0x00,0xF8,0x1E,0xF3,0x2E}};
static const CLSID CLSID_JPEG = {0x557CF401,0x1A04,0x11D3,{0x9A,0x73,0x00,0x00,0xF8,0x1E,0xF3,0x2E}};

typedef struct { int x, y, w, h; } RectI;

static HWND g_hwnd;
static ULONG_PTR g_gdi;
static int g_themeDark = 0;
static GpImage *g_source = NULL;
static GpImage *g_fitted = NULL;
static GpImage *g_logo = NULL;
static BYTE *g_sourcePixels = NULL;
static int g_sw = 1920, g_sh = 1080;
static int g_mode = 0;      /* 0 cobrir, 1 ajustar, 2 esticar */
static int g_simulate = 0;
static int g_dark = 0;
static wchar_t g_sourcePath[MAX_PATH];
static wchar_t g_exeDir[MAX_PATH];
static wchar_t g_pluginDir[MAX_PATH];
static wchar_t g_fitFile[MAX_PATH];
static wchar_t g_stateFile[MAX_PATH];
static wchar_t g_sourceFile[MAX_PATH];
static wchar_t g_bundleFile[MAX_PATH];
static wchar_t g_historyFile[MAX_PATH] = L"";
static wchar_t g_animFile[MAX_PATH] = L"";
static int g_animated = 0;
static int g_slideshow = 0;
static int g_slideTick = 0;
static int g_interval = 10;      /* 5 / 10 / 30 / 60 segundos */
static int g_shuffle = 0;
static int g_startMin = 0;
static int g_hotkey = 1;
static int g_timeRules = 0;
static int g_darkLevel = 1;
static int g_videoFps = 12;
static int g_videoScale = 960;
static wchar_t g_settingsFile[MAX_PATH] = L"";
static wchar_t g_modeFile[MAX_PATH] = L"";
static wchar_t g_previewFile[MAX_PATH] = L"";
static int g_animSeq = 0;
static int g_themeSync = 0;
static int g_winThemeDark = -1;
static ARGB g_accent = (ARGB)0xFF7060F8;
static int g_accentReady = 0;
static REAL g_saturation = 1.0f;
static int g_themeWasDark = -1;
static wchar_t g_history[10][MAX_PATH];
static int g_historyCount = 0;
static int g_slideSel[10];
static int g_slideSelCount = 0;
static HINSTANCE g_hInst = NULL;
static NOTIFYICONDATAW g_nid;
#define WM_APP_TRAY (WM_USER + 1)
#define WM_APP_VIDEO_DONE (WM_USER + 2)

static int ConvertVideoToWebP(const wchar_t *input, wchar_t *outPath);

typedef struct { wchar_t path[MAX_PATH]; } VideoJob;
static int g_converting = 0;
static int g_applyPending = 0;

static DWORD WINAPI VideoThread(LPVOID param) {
    VideoJob *job = (VideoJob *)param;
    wchar_t out[MAX_PATH];
    int ok = ConvertVideoToWebP(job->path, out);
    PostMessageW(g_hwnd, WM_APP_VIDEO_DONE, ok ? 1 : 0, (LPARAM)job);
    return 0;
}
#define ID_TRAY_SHOW 300
#define ID_TRAY_PICK 301
#define ID_TRAY_CLEAR 302
#define ID_TRAY_EXIT 303
#define ID_TRAY_HIST 400
#define ID_MNU_INTERVAL 600
#define ID_MNU_ORDER 601
#define ID_MNU_VIDEO 602
#define ID_MNU_OPTIONS 603
#define ID_MNU_REMOVE 604
#define ID_INTERVAL_BASE 610
#define ID_FPS_BASE 620
#define ID_SCALE_BASE 630
#define ID_OPT_MIN 640
#define ID_OPT_HOTKEY 641
#define ID_OPT_TIME 642
#define ID_OPT_REPAIR 643
#define ID_OPT_FOLDER 644
#define ID_OPT_COPY 645
#define ID_OPT_THEMESYNC 646
#define ID_OPT_CHANGELOG 647
#define ID_OPT_ROLLBACK 648
#define ID_OPT_UNINSTALL 649
#define ID_SAT_BASE 660
#define ID_REMOVE_BASE 700
static wchar_t g_legacyStateFile[MAX_PATH] = L"";
static wchar_t g_legacyFitFile[MAX_PATH] = L"";
static int g_installedNow = 0;
static char g_status[256] = "Pronto. Escolha uma imagem.";
static int g_statusError = 0;

/* notificação rica dentro da app */
static wchar_t g_toastTitle[128] = L"";
static wchar_t g_toastMsg[300] = L"";
static int g_toastEnd = 0;
static int g_toastKind = 0;
static RectI r_toast = {0, 0, 0, 0};

static RECT ToastRect(void) {
    RECT rc = {r_toast.x, r_toast.y, r_toast.x + r_toast.w, r_toast.y + r_toast.h};
    return rc;
}

static int FileExistsW(const wchar_t *p);
static int ExtractResource(const wchar_t *name, const wchar_t *target);
static void ResolveLocations(void);
static void ExtractAccent(void);
static void MakeUniqueAnimPath(const wchar_t *ext);

static void ShowToast(const wchar_t *title, const wchar_t *msg, int kind) {
    wcsncpy(g_toastTitle, title, 127); g_toastTitle[127] = 0;
    wcsncpy(g_toastMsg, msg, 299); g_toastMsg[299] = 0;
    g_toastKind = kind;
    g_toastEnd = (int)GetTickCount() + 5200;
    r_toast.x = W - 400; r_toast.y = H - 190; r_toast.w = 370; r_toast.h = 76;
    if (g_hwnd) {
        SetTimer(g_hwnd, 2, 100, NULL);
        InvalidateRect(g_hwnd, NULL, FALSE);
    }
}

/* Notificação nativa do Windows através do ícone da bandeja. */
static void NotifyWindows(const wchar_t *title, const wchar_t *msg) {
    g_nid.uFlags |= NIF_INFO;
    g_nid.dwInfoFlags = NIIF_INFO;
    wcsncpy(g_nid.szInfoTitle, title, 63);
    g_nid.szInfoTitle[63] = 0;
    wcsncpy(g_nid.szInfo, msg, 255);
    g_nid.szInfo[255] = 0;
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
    g_nid.uFlags &= ~NIF_INFO;
}

static void LoadHistory(void) {
    g_historyCount = 0;
    if (!g_historyFile[0]) return;
    FILE *f = _wfopen(g_historyFile, L"rb");
    if (!f) return;
    char line[2048];
    while (fgets(line, sizeof(line), f) && g_historyCount < 10) {
        size_t n = strlen(line);
        while (n && (line[n-1] == '\n' || line[n-1] == '\r')) line[--n] = 0;
        if (n < 3) continue;
        wchar_t wide[MAX_PATH];
        if (MultiByteToWideChar(CP_UTF8, 0, line, -1, wide, MAX_PATH) > 0 && wide[0]) {
            int dup = 0;
            for (int i = 0; i < g_historyCount; i++) if (wcscmp(g_history[i], wide) == 0) { dup = 1; break; }
            if (!dup) {
                wcsncpy(g_history[g_historyCount++], wide, MAX_PATH - 1);
                g_history[g_historyCount-1][MAX_PATH-1] = 0;
            }
        }
    }
    fclose(f);
}

static void SaveHistoryFile(void) {
    if (!g_historyFile[0]) return;
    FILE *f = _wfopen(g_historyFile, L"wb");
    if (!f) return;
    for (int i = 0; i < g_historyCount; i++) {
        char line[2048];
        int n = WideCharToMultiByte(CP_UTF8, 0, g_history[i], -1, line, sizeof(line) - 2, NULL, NULL);
        if (n > 0) { line[n-1] = '\n'; fwrite(line, 1, n, f); }
    }
    fclose(f);
}

static void AddHistory(const wchar_t *path) {
    if (!g_historyFile[0] || !path[0]) return;
    int exists = 0;
    for (int i = 0; i < g_historyCount; i++) if (wcscmp(g_history[i], path) == 0) { exists = 1; break; }
    if (!exists) {
        if (g_historyCount < 10) g_historyCount++;
        for (int i = g_historyCount - 1; i > 0; i--)
            wcsncpy(g_history[i], g_history[i-1], MAX_PATH - 1);
        wcsncpy(g_history[0], path, MAX_PATH - 1);
        g_history[0][MAX_PATH-1] = 0;
    }
    FILE *f = _wfopen(g_historyFile, L"wb");
    if (!f) return;
    for (int i = 0; i < g_historyCount; i++) {
        char line[2048];
        int n = WideCharToMultiByte(CP_UTF8, 0, g_history[i], -1, line, sizeof(line) - 2, NULL, NULL);
        if (n > 0) { line[n-1] = '\n'; fwrite(line, 1, n, f); }
    }
    fclose(f);
}
static int g_hover = -1;    /* indice do botao sob o mouse */

static RectI r_preview = {104, 154, 700, 368};
static RectI r_pick    = {104, 576, 190, 46};
static RectI r_apply   = {850, 680, 180, 48};
static RectI r_remove  = {1042, 680, 100, 48};
static RectI r_mode    = {850, 200, 290, 66};
static RectI r_toggle  = {850, 320, 290, 50};
static RectI r_sim     = {850, 405, 290, 50};
static RectI r_slides  = {850, 580, 290, 42};
static RectI r_theme   = {1004, 8, 48, 44};
static RectI r_min     = {1082, 8, 40, 40};
static RectI r_close   = {1128, 8, 40, 40};

static HFONT hFontSmall, hFontTiny, hFontBold, hFontTitle, hFontNote;
static wchar_t statusw_global[300];

typedef struct { DWORD *pids; DWORD count; int bestW, bestH; } EnumCtx;

static int inside(RectI r, int x, int y) {
    return x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h;
}

static COLORREF rgb(int argb) {
    return RGB((argb >> 16) & 255, (argb >> 8) & 255, argb & 255);
}

static void text(HDC hdc, const wchar_t *s, int x, int y, int w, int h, HFONT f, int color, UINT flags) {
    HFONT old = (HFONT)SelectObject(hdc, f);
    SetTextColor(hdc, rgb(color));
    SetBkMode(hdc, TRANSPARENT);
    RECT rc = {x, y, x + w, y + h};
    DrawTextW(hdc, s, -1, &rc, flags);
    SelectObject(hdc, old);
}

static GpPath * roundpath(int x, int y, int w, int h, int radius) {
    GpPath * p = NULL;
    GdipCreatePath(0, &p);
    GdipAddPathArcI(p, x, y, radius * 2, radius * 2, 180, 90);
    GdipAddPathArcI(p, x + w - radius * 2, y, radius * 2, radius * 2, 270, 90);
    GdipAddPathArcI(p, x + w - radius * 2, y + h - radius * 2, radius * 2, radius * 2, 0, 90);
    GdipAddPathArcI(p, x, y + h - radius * 2, radius * 2, radius * 2, 90, 90);
    GdipClosePathFigure(p);
    return p;
}

static void fillround(GpGraphics *g, int x, int y, int w, int h, int radius, ARGB color) {
    GpPath * p = roundpath(x, y, w, h, radius);
    GpBrush *b = NULL;
    GdipCreateSolidFill(color, &b);
    GdipFillPath(g, b, p);
    GdipDeleteBrush(b);
    GdipDeletePath(p);
}

static void drawround(HDC hdc, int x, int y, int w, int h, int radius, COLORREF color) {
    GpPath * p = roundpath(x, y, w, h, radius);
    GpGraphics *g = NULL;
    GpPen *pen = NULL;
    GdipCreateFromHDC(hdc, &g);
    {
        DWORD r = color & 255, gg = (color >> 8) & 255, b = (color >> 16) & 255;
        GdipCreatePen1((ARGB)(0xFF000000 | (r << 16) | (gg << 8) | b), 1.0f, UnitPixel, &pen);
    }
    GdipDrawPath(g, pen, p);
    GdipDeletePen(pen);
    GdipDeleteGraphics(g);
    GdipDeletePath(p);
}

BOOL CALLBACK EnumCb(HWND h, LPARAM l);

static void DetectResolution(void) {
    DWORD pids[512];
    DWORD count = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W pe;
        pe.dwSize = sizeof(pe);
        if (Process32FirstW(snap, &pe)) {
            do {
                if (wcsstr(pe.szExeFile, L"opencode") && count < 512)
                    pids[count++] = pe.th32ProcessID;
            } while (Process32NextW(snap, &pe));
        }
        CloseHandle(snap);
    }

    EnumCtx ctx;
    ctx.pids = pids; ctx.count = count; ctx.bestW = 0; ctx.bestH = 0;

    EnumWindows(EnumCb, (LPARAM)&ctx);
    if (ctx.bestW > 0) { g_sw = ctx.bestW; g_sh = ctx.bestH; }
}

BOOL CALLBACK EnumCb(HWND h, LPARAM l) {
    EnumCtx *ctx = (EnumCtx *)l;
    if (!IsWindowVisible(h)) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    int found = 0;
    for (DWORD i = 0; i < ctx->count; i++) if (ctx->pids[i] == pid) { found = 1; break; }
    if (!found) return TRUE;

    wchar_t title[256];
    if (GetWindowTextW(h, title, 256) == 0) return TRUE;

    RECT rc;
    if (!GetClientRect(h, &rc)) return TRUE;
    int w = rc.right - rc.left;
    int hh = rc.bottom - rc.top;
    if (w < 480 || hh < 320) return TRUE;
    if (w * hh > ctx->bestW * ctx->bestH) { ctx->bestW = w; ctx->bestH = hh; }
    return TRUE;
}

static void JoinPath(wchar_t *out, const wchar_t *dir, const wchar_t *name) {
    wcsncpy(out, dir, MAX_PATH - 1);
    out[MAX_PATH - 1] = 0;
    size_t n = wcslen(out);
    if (n && out[n - 1] != L'\\' && out[n - 1] != L'/') { out[n] = L'\\'; out[n + 1] = 0; }
    wcsncat(out, name, MAX_PATH - wcslen(out) - 1);
}

static void ToForward(wchar_t *s) {
    for (wchar_t *p = s; *p; p++) if (*p == L'\\') *p = L'/';
}

static void WriteUtf8File(const wchar_t *path, const wchar_t *value) {
    int n = WideCharToMultiByte(CP_UTF8, 0, value, -1, NULL, 0, NULL, NULL);
    if (n <= 0) return;
    char *buf = (char *)malloc((size_t)n + 1);
    if (!buf) return;
    WideCharToMultiByte(CP_UTF8, 0, value, -1, buf, n, NULL, NULL);
    FILE *f = _wfopen(path, L"wb");
    if (f) { fwrite(buf, 1, (size_t)(n - 1), f); fclose(f); }
    free(buf);
}

static int CopyOne(const wchar_t *from, const wchar_t *to) {
    if (!from[0] || !to[0]) return 0;
    HANDLE h = CreateFileW(from, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    HANDLE o = CreateFileW(to, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (o == INVALID_HANDLE_VALUE) { CloseHandle(h); return 0; }
    BYTE buf[16384];
    DWORD got = 0, put = 0;
    int ok = 1;
    while (ReadFile(h, buf, sizeof(buf), &got, NULL) && got) {
        if (!WriteFile(o, buf, got, &put, NULL) || put != got) { ok = 0; break; }
    }
    CloseHandle(h);
    CloseHandle(o);
    return ok;
}

static void SaveFitted(void) {
    wchar_t chosen[MAX_PATH];

    if (g_animated && g_sourcePath[0] && FileExistsW(g_sourcePath)) {
        /* GIF / WebP animados são copiados tal qual: o CSS do browser anima-os. */
        if (wcscmp(g_sourcePath, g_animFile) != 0) CopyOne(g_sourcePath, g_animFile);
        wcsncpy(chosen, g_animFile, MAX_PATH - 1);
    } else {
        /* JPEG em vez de PNG: ficheiro muito menor, atualização mais rápida. */
        if (g_fitted) GdipSaveImageToFile(g_fitted, g_fitFile, &CLSID_JPEG, NULL);
        wcsncpy(chosen, g_fitFile, MAX_PATH - 1);
    }
    chosen[MAX_PATH - 1] = 0;

    wchar_t forward[MAX_PATH];
    wcsncpy(forward, chosen, MAX_PATH - 1);
    forward[MAX_PATH - 1] = 0;
    ToForward(forward);
    WriteUtf8File(g_stateFile, forward);
    if (g_legacyStateFile[0]) WriteUtf8File(g_legacyStateFile, forward);

    /* Modo de enquadramento viajunto com o fundo: o plugin ajusta o CSS. */
    if (g_modeFile[0]) {
        static const wchar_t *modeNames[5] = {L"cover", L"contain", L"stretch", L"center", L"tile"};
        WriteUtf8File(g_modeFile, modeNames[g_mode]);
    }
}

static void Refit(void) {
    if (!g_source) return;
    if (g_fitted) { GdipDisposeImage(g_fitted); g_fitted = NULL; }

    GpBitmap *bmp = NULL;
    if (GdipCreateBitmapFromScan0(g_sw, g_sh, 0, PixelFormat24bppRGB, NULL, &bmp) != Ok) return;
    GpGraphics *g = NULL;
    GdipGetImageGraphicsContext((GpImage *)bmp, &g);
    GdipSetInterpolationMode(g, InterpolationModeHighQualityBicubic);
    GdipSetSmoothingMode(g, SmoothingModeHighQuality);
    GdipSetPixelOffsetMode(g, PixelOffsetModeHighQuality);

    UINT sw = 0, sh = 0;
    GdipGetImageWidth(g_source, &sw);
    GdipGetImageHeight(g_source, &sh);

    /* Saturação configurável */
    GpImageAttributes *attrs = NULL;
    if (g_saturation != 1.0f) {
        ColorMatrix cm;
        ZeroMemory(&cm, sizeof(cm));
        cm.m[0][0] = g_saturation; cm.m[1][1] = g_saturation; cm.m[2][2] = g_saturation;
        cm.m[3][3] = 1.0f; cm.m[4][4] = 1.0f;
        if (GdipCreateImageAttributes(&attrs) == Ok)
            GdipSetImageAttributesColorMatrix(attrs, ColorAdjustTypeDefault, TRUE, &cm, NULL, ColorMatrixFlagsDefault);
    }

    if (g_mode == 2) {
        GdipDrawImageRectRectI(g, g_source, 0, 0, g_sw, g_sh, 0, 0, (INT)sw, (INT)sh, UnitPixel, attrs, NULL, NULL);
    } else if (g_mode == 3) {
        /* centrar à escala natural */
        GpBrush *b = NULL;
        GdipCreateSolidFill((ARGB)0xFF08090D, &b);
        GdipFillRectangleI(g, b, 0, 0, g_sw, g_sh);
        GdipDeleteBrush(b);
        GdipDrawImageRectRectI(g, g_source, (g_sw - (int)sw) / 2, (g_sh - (int)sh) / 2,
                               (int)sw, (int)sh, 0, 0, (INT)sw, (INT)sh, UnitPixel, attrs, NULL, NULL);
    } else if (g_mode == 4) {
        /* ladrilhar */
        for (int y = 0; y < g_sh; y += (int)sh)
            for (int x = 0; x < g_sw; x += (int)sw)
                GdipDrawImageRectRectI(g, g_source, x, y, (int)sw, (int)sh,
                                       0, 0, (INT)sw, (INT)sh, UnitPixel, attrs, NULL, NULL);
    } else {
        double scale = g_mode == 0
            ? (double)fmax((double)g_sw / sw, (double)g_sh / sh)
            : (double)fmin((double)g_sw / sw, (double)g_sh / sh);
        int w = (int)ceil(sw * scale), h = (int)ceil(sh * scale);
        int x = (g_sw - w) / 2, y = (g_sh - h) / 2;
        if (g_mode == 1) {
            GpBrush *b = NULL;
            GdipCreateSolidFill((ARGB)0xFF08090D, &b);
            GdipFillRectangleI(g, b, 0, 0, g_sw, g_sh);
            GdipDeleteBrush(b);
        }
        GdipDrawImageRectRectI(g, g_source, x, y, w, h, 0, 0, (INT)sw, (INT)sh, UnitPixel, attrs, NULL, NULL);
    }
    if (attrs) GdipDisposeImageAttributes(attrs);
    if (g_darkLevel > 0) {
        static const ARGB shades[4] = { 0, 0x70050912, 0xA0050912, 0xC0050912 };
        GpBrush *shade = NULL;
        GdipCreateSolidFill(shades[g_darkLevel], &shade);
        GdipFillRectangleI(g, shade, 0, 0, g_sw, g_sh);
        GdipDeleteBrush(shade);
    }
    GdipDeleteGraphics(g);
    g_fitted = (GpImage *)bmp;
    /* Não gravar em disco aqui: os toggles devem ser imediatos.
       A gravação acontece só ao clicar em "Aplicar fundo". */
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static HRESULT LoadImageWithWIC(const wchar_t *path, GpImage **imageOut, BYTE **pixelsOut) {
    IWICImagingFactory *factory = NULL;
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICFormatConverter *converter = NULL;
    BYTE *pixels = NULL;
    UINT width = 0, height = 0, stride = 0, bytes = 0;
    HRESULT hr = CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER,
                                  &IID_IWICImagingFactory, (void **)&factory);
    if (FAILED(hr)) goto done;
    hr = IWICImagingFactory_CreateDecoderFromFilename(factory, path, NULL, GENERIC_READ,
                                                        WICDecodeMetadataCacheOnLoad, &decoder);
    if (FAILED(hr)) goto done;
    hr = IWICBitmapDecoder_GetFrame(decoder, 0, &frame);
    if (FAILED(hr)) goto done;
    hr = IWICBitmapFrameDecode_GetSize(frame, &width, &height);
    if (FAILED(hr) || !width || !height || width > 32768 || height > 32768) { hr = E_FAIL; goto done; }
    if ((ULONGLONG)width * height * 4 > 536870912ULL) { hr = E_OUTOFMEMORY; goto done; }
    stride = width * 4;
    bytes = stride * height;
    pixels = (BYTE *)CoTaskMemAlloc(bytes);
    if (!pixels) { hr = E_OUTOFMEMORY; goto done; }
    hr = IWICImagingFactory_CreateFormatConverter(factory, &converter);
    if (FAILED(hr)) goto done;
    hr = IWICFormatConverter_Initialize(converter, (IWICBitmapSource *)frame,
                                        &GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone,
                                        NULL, 0.0, WICBitmapPaletteTypeCustom);
    if (FAILED(hr)) goto done;
    hr = IWICBitmapSource_CopyPixels((IWICBitmapSource *)converter, NULL, stride, bytes, pixels);
    if (FAILED(hr)) goto done;
    {
        GpBitmap *bmp = NULL;
        if (GdipCreateBitmapFromScan0((INT)width, (INT)height, (INT)stride,
                                      PixelFormat32bppARGB, pixels, &bmp) != Ok) {
            hr = E_FAIL; goto done;
        }
        *imageOut = (GpImage *)bmp;
        *pixelsOut = pixels;
        pixels = NULL;
    }
    hr = S_OK;
done:
    if (pixels) CoTaskMemFree(pixels);
    if (converter) IWICFormatConverter_Release(converter);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    if (factory) IWICImagingFactory_Release(factory);
    return hr;
}

/* Descodificador WebP oficial (libwebp 1.4.0) incluído na pasta do pacote. */
typedef unsigned char *(*WebPDecodeBGRA_fn)(const unsigned char *, size_t, int *, int *);
typedef void (*WebPFree_fn)(void *);

static HRESULT LoadWebPWithDll(const wchar_t *path, GpImage **imageOut, BYTE **pixelsOut) {
    wchar_t dll[MAX_PATH];
    JoinPath(dll, g_exeDir, L"libwebp.dll");
    HMODULE lib = LoadLibraryW(dll);
    if (!lib) {
        JoinPath(dll, g_pluginDir, L"libwebp.dll");
        lib = LoadLibraryW(dll);
    }
    if (!lib) lib = LoadLibraryW(L"libwebp.dll");
    if (!lib) return E_FAIL;

    WebPDecodeBGRA_fn decode = (WebPDecodeBGRA_fn)GetProcAddress(lib, "WebPDecodeBGRA");
    WebPFree_fn wfree = (WebPFree_fn)GetProcAddress(lib, "WebPFree");
    if (!decode || !wfree) { FreeLibrary(lib); return E_FAIL; }

    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) { FreeLibrary(lib); return E_FAIL; }
    DWORD size = GetFileSize(h, NULL);
    if (size == 0 || size > 200 * 1024 * 1024) { CloseHandle(h); FreeLibrary(lib); return E_FAIL; }
    unsigned char *raw = (unsigned char *)malloc(size);
    if (!raw) { CloseHandle(h); FreeLibrary(lib); return E_FAIL; }
    DWORD got = 0;
    if (!ReadFile(h, raw, size, &got, NULL) || got != size) { free(raw); CloseHandle(h); FreeLibrary(lib); return E_FAIL; }
    CloseHandle(h);

    int w = 0, hh = 0;
    unsigned char *bgra = decode(raw, size, &w, &hh);
    free(raw);
    if (!bgra || w <= 0 || hh <= 0) { FreeLibrary(lib); return E_FAIL; }

    size_t bytes = (size_t)w * hh * 4;
    BYTE *copy = (BYTE *)CoTaskMemAlloc(bytes);
    if (!copy) { wfree(bgra); FreeLibrary(lib); return E_FAIL; }
    memcpy(copy, bgra, bytes);
    wfree(bgra);
    FreeLibrary(lib);

    GpBitmap *bmp = NULL;
    if (GdipCreateBitmapFromScan0(w, hh, w * 4, PixelFormat32bppARGB, copy, &bmp) != Ok) {
        CoTaskMemFree(copy);
        return E_FAIL;
    }
    *imageOut = (GpImage *)bmp;
    *pixelsOut = copy;
    return S_OK;
}

/* Converte um vídeo num WebP animado usando o ffmpeg incluído no exe. */
static int ConvertVideoToWebP(const wchar_t *input, wchar_t *outPath) {
    wchar_t ff[MAX_PATH];
    JoinPath(ff, g_pluginDir, L"ffmpeg.exe");
    if (!FileExistsW(ff)) ExtractResource(L"FFMPEG_EXE", ff);

    /* Saída única com extensão .webp — nunca sobrescreve o fundo já aplicado. */
    if (!wcsstr(g_animFile, L"wallpaper-anim-")) MakeUniqueAnimPath(L".webp");
    wcsncpy(outPath, g_animFile, MAX_PATH - 1);
    outPath[MAX_PATH - 1] = 0;
    DeleteFileW(outPath);

    wchar_t cmd[8192];
    _snwprintf(cmd, 8191,
        L"\"%s\" -y -hide_banner -loglevel error -i \"%s\" -vf fps=%d,scale=%d:-1:flags=lanczos -c:v libwebp_anim -quality 60 -loop 0 \"%s\"",
        ff, input, g_videoFps, g_videoScale, outPath);
    cmd[8191] = 0;

    wchar_t logPath[MAX_PATH];
    JoinPath(logPath, g_pluginDir, L"ffmpeg-log.txt");
    HANDLE hLog = CreateFileW(logPath, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);
    if (hLog != INVALID_HANDLE_VALUE) {
        si.dwFlags |= STARTF_USESTDHANDLES;
        si.hStdOutput = hLog;
        si.hStdError = hLog;
    }
    if (!CreateProcessW(NULL, cmd, NULL, NULL, hLog != INVALID_HANDLE_VALUE,
                        CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        if (hLog != INVALID_HANDLE_VALUE) CloseHandle(hLog);
        return 0;
    }
    WaitForSingleObject(pi.hProcess, 180000);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    if (hLog != INVALID_HANDLE_VALUE) CloseHandle(hLog);

    HANDLE h = CreateFileW(outPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    DWORD size = GetFileSize(h, NULL);
    CloseHandle(h);
    return code == 0 && size > 2048;
}

/* Cada animação tem um ficheiro único: nunca sobrescreve o fundo já aplicado. */
static void MakeUniqueAnimPath(const wchar_t *ext) {
    wchar_t name[96];
    wsprintfW(name, L"wallpaper-anim-%d%s", ++g_animSeq, ext);
    JoinPath(g_animFile, g_pluginDir, name);
}

/* Mostra uma imagem/vídeo na prévia sem gravar o estado do fundo. */
static int SetPreviewFrom(const wchar_t *path) {
    GpImage *img = NULL;
    BYTE *pixels = NULL;
    const wchar_t *ext = wcsrchr(path, L'.');
    int isWebP = ext && (_wcsicmp(ext, L".webp") == 0);
    int loaded = 0;

    if (isWebP) loaded = SUCCEEDED(LoadWebPWithDll(path, &img, &pixels));
    if (!loaded && GdipLoadImageFromFile(path, &img) == Ok) loaded = 1;
    if (!loaded && FAILED(LoadImageWithWIC(path, &img, &pixels))) return 0;

    if (g_source) GdipDisposeImage(g_source);
    if (g_sourcePixels) CoTaskMemFree(g_sourcePixels);
    g_sourcePixels = pixels;
    g_source = img;
    ExtractAccent();
    g_animated = ext && (_wcsicmp(ext, L".gif") == 0 || _wcsicmp(ext, L".webp") == 0);
    if (g_animated) {
        if (!wcsstr(path, L"wallpaper-anim-"))
            MakeUniqueAnimPath(isWebP ? L".webp" : L".gif");
        else {
            wcsncpy(g_animFile, path, MAX_PATH - 1);
            g_animFile[MAX_PATH - 1] = 0;
        }
    }
    Refit();
    return 1;
}

/* Primeira frame de um vídeo, para a prévia aparecer logo. */
static int ExtractFirstFrame(const wchar_t *input, const wchar_t *out) {
    wchar_t ff[MAX_PATH];
    JoinPath(ff, g_pluginDir, L"ffmpeg.exe");
    if (!FileExistsW(ff)) ExtractResource(L"FFMPEG_EXE", ff);
    DeleteFileW(out);

    wchar_t cmd[8192];
    _snwprintf(cmd, 8191,
        L"\"%s\" -y -hide_banner -loglevel error -i \"%s\" -frames:v 1 -vf scale=960:-1 -q:v 2 \"%s\"",
        ff, input, out);
    cmd[8191] = 0;

    HANDLE hNul = CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);
    if (hNul != INVALID_HANDLE_VALUE) {
        si.dwFlags |= STARTF_USESTDHANDLES;
        si.hStdOutput = hNul;
        si.hStdError = hNul;
    }
    if (!CreateProcessW(NULL, cmd, NULL, NULL, hNul != INVALID_HANDLE_VALUE,
                        CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        if (hNul != INVALID_HANDLE_VALUE) CloseHandle(hNul);
        return 0;
    }
    WaitForSingleObject(pi.hProcess, 10000);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    if (hNul != INVALID_HANDLE_VALUE) CloseHandle(hNul);
    return FileExistsW(out);
}

static void LoadImageFile(const wchar_t *path) {
    wchar_t actual[MAX_PATH];
    wcsncpy(actual, path, MAX_PATH - 1);
    actual[MAX_PATH - 1] = 0;

    const wchar_t *rawExt = wcsrchr(actual, L'.');
    int isVideo = rawExt && (_wcsicmp(rawExt, L".mp4") == 0 || _wcsicmp(rawExt, L".webm") == 0 ||
                             _wcsicmp(rawExt, L".mov") == 0 || _wcsicmp(rawExt, L".avi") == 0 ||
                             _wcsicmp(rawExt, L".mkv") == 0 || _wcsicmp(rawExt, L".m4v") == 0);

    if (isVideo) {
        if (g_converting) {
            ShowToast(L"A converter", L"Já há um vídeo a ser processado.", 1);
            return;
        }
        if (!g_previewFile[0]) JoinPath(g_previewFile, g_pluginDir, L"video-preview.jpg");
        if (ExtractFirstFrame(actual, g_previewFile)) SetPreviewFrom(g_previewFile);
        strcpy(g_status, "Pré-visualização pronta. Clique em Aplicar fundo.");
        g_statusError = 0;
        g_converting = 1;
        VideoJob *job = (VideoJob *)malloc(sizeof(VideoJob));
        if (!job) { g_converting = 0; return; }
        wcsncpy(job->path, actual, MAX_PATH - 1);
        job->path[MAX_PATH - 1] = 0;
        CreateThread(NULL, 0, VideoThread, job, 0, NULL);
        InvalidateRect(g_hwnd, NULL, FALSE);
        return; /* conclusão chega por WM_APP_VIDEO_DONE */
    }

    if (!SetPreviewFrom(actual)) {
        strcpy(g_status, "Formato nao reconhecido. Use PNG, JPG, WEBP, GIF, MP4 ou BMP.");
        g_statusError = 1;
        InvalidateRect(g_hwnd, NULL, FALSE);
        return;
    }

    wcsncpy(g_sourcePath, actual, MAX_PATH - 1);
    g_sourcePath[MAX_PATH - 1] = 0;
    WriteUtf8File(g_sourceFile, actual);
    AddHistory(actual);
    strcpy(g_status, g_animated ? "Animação pronta. Clique em Aplicar fundo." : "Imagem pronta. Clique em Aplicar fundo.");
    g_statusError = 0;
    ShowToast(L"Pré-visualização", L"Imagem pronta. Clique em Aplicar fundo para mudar o fundo.", 1);
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static void ExtractAccent(void) {
    if (!g_sourcePixels) return;
    UINT w = 0, h = 0;
    GdipGetImageWidth(g_source, &w);
    GdipGetImageHeight(g_source, &h);
    if (!w || !h) return;
    long r = 0, gch = 0, b = 0, n = 0;
    for (UINT y = 0; y < h; y += (h / 16 + 1)) {
        for (UINT x = 0; x < w; x += (w / 16 + 1)) {
            BYTE *p = g_sourcePixels + (y * w + x) * 4;
            b += p[0]; gch += p[1]; r += p[2];
            n++;
        }
    }
    if (!n) return;
    int rr = (int)(r / n), gg = (int)(gch / n), bb = (int)(b / n);
    g_accent = (ARGB)(0xFF000000 | (rr << 16) | (gg << 8) | bb);
    g_accentReady = 1;
}

static void Pick(void) {
    wchar_t file[MAX_PATH] = L"";
    OPENFILENAMEW ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hwnd;
    ofn.lpstrFilter = L"Imagens e vídeos\0*.png;*.jpg;*.jpeg;*.webp;*.gif;*.bmp;*.tif;*.tiff;*.ico;*.mp4;*.webm;*.mov;*.avi;*.mkv;*.m4v\0Imagens\0*.png;*.jpg;*.jpeg;*.webp;*.gif;*.bmp;*.tif;*.tiff;*.ico\0Vídeos\0*.mp4;*.webm;*.mov;*.avi;*.mkv;*.m4v\0Todos os arquivos\0*.*\0\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_EXPLORER | OFN_HIDEREADONLY;
    ofn.lpstrTitle = L"Escolher imagem de fundo";
    if (GetOpenFileNameW(&ofn)) LoadImageFile(file);
}

static void Apply(void) {
    if (g_converting) {
        /* Aplicar assim que a conversão terminar, sem popup nem aviso. */
        g_applyPending = 1;
        return;
    }
    if (!g_fitted) {
        strcpy(g_status, "Escolha uma imagem antes de aplicar.");
        g_statusError = 1;
    } else {
        SaveFitted();
        strcpy(g_status, "Fundo aplicado. O OpenCode atualiza sozinho em segundos.");
        g_statusError = 0;
        InvalidateRect(g_hwnd, NULL, FALSE);

        ShowToast(L"Tema atualizado", L"Personalizada — o OpenCode aplica a imagem em segundos.", 0);
        NotifyWindows(L"Tema atualizado", L"Personalizada — fundo aplicado.");
    }
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static void Remove(void) {
    if (g_source) { GdipDisposeImage(g_source); g_source = NULL; }
    if (g_sourcePixels) { CoTaskMemFree(g_sourcePixels); g_sourcePixels = NULL; }
    if (g_fitted) { GdipDisposeImage(g_fitted); g_fitted = NULL; }
    DeleteFileW(g_fitFile);
    if (g_animFile[0]) DeleteFileW(g_animFile);
    g_animated = 0;
    WriteUtf8File(g_stateFile, L"");
    WriteUtf8File(g_sourceFile, L"");
    if (g_legacyStateFile[0]) {
        DeleteFileW(g_legacyFitFile);
        WriteUtf8File(g_legacyStateFile, L"");
    }
    g_sourcePath[0] = 0;
    strcpy(g_status, "Fundo removido.");
    g_statusError = 0;
    ShowToast(L"Fundo removido", L"O OpenCode voltou ao tema original.", 2);
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static void SaveSettings(void) {
    if (!g_settingsFile[0]) return;
    FILE *f = _wfopen(g_settingsFile, L"wb");
    if (!f) return;
    fwprintf(f, L"interval=%d\nshuffle=%d\nstartmin=%d\nhotkey=%d\ntimerules=%d\ndark=%d\nfps=%d\nscale=%d\nthemesync2=%d\nsaturation=%d\n",
             g_interval, g_shuffle, g_startMin, g_hotkey, g_timeRules, g_darkLevel, g_videoFps, g_videoScale, g_themeSync,
             (int)(g_saturation * 100));
    fclose(f);
}

static void LoadSettings(void) {
    if (!g_settingsFile[0]) return;
    FILE *f = _wfopen(g_settingsFile, L"rb");
    if (!f) return;
    wchar_t line[256];
    while (fgetws(line, 256, f)) {
        int v = 0;
        if (!wcsncmp(line, L"interval=", 9)) { v = _wtoi(line + 9); if (v == 5 || v == 10 || v == 30 || v == 60) g_interval = v; }
        else if (!wcsncmp(line, L"shuffle=", 8)) g_shuffle = _wtoi(line + 8) != 0;
        else if (!wcsncmp(line, L"startmin=", 9)) g_startMin = _wtoi(line + 9) != 0;
        else if (!wcsncmp(line, L"hotkey=", 7)) g_hotkey = _wtoi(line + 7) != 0;
        else if (!wcsncmp(line, L"timerules=", 10)) g_timeRules = _wtoi(line + 10) != 0;
        else if (!wcsncmp(line, L"dark=", 5)) { v = _wtoi(line + 5); if (v >= 0 && v <= 3) g_darkLevel = v; }
        else if (!wcsncmp(line, L"fps=", 4)) { v = _wtoi(line + 4); if (v >= 5 && v <= 30) g_videoFps = v; }
        else if (!wcsncmp(line, L"scale=", 6)) { v = _wtoi(line + 6); if (v >= 480 && v <= 1920) g_videoScale = v; }
        else if (!wcsncmp(line, L"themesync2=", 11)) g_themeSync = _wtoi(line + 11) != 0;
        else if (!wcsncmp(line, L"saturation=", 11)) { v = _wtoi(line + 11); if (v >= 50 && v <= 200) g_saturation = (REAL)v / 100.0f; }
    }
    fclose(f);
}

static void LoadSaved(void) {
    const wchar_t *files[] = { g_sourceFile, g_stateFile };
    for (int i = 0; i < 2; i++) {
        FILE *f = _wfopen(files[i], L"rb");
        if (!f) continue;
        char buf[2048];
        size_t n = fread(buf, 1, sizeof(buf) - 1, f);
        fclose(f);
        buf[n] = 0;
        char *p = buf;
        /* remove BOM UTF-8 e quebras de linha */
        if ((unsigned char)p[0] == 0xEF && (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF) p += 3;
        n = strlen(p);
        while (n > 0 && (p[n - 1] == '\n' || p[n - 1] == '\r')) p[--n] = 0;
        wchar_t wide[MAX_PATH];
        if (MultiByteToWideChar(CP_UTF8, 0, p, -1, wide, MAX_PATH) > 0 && wide[0]) {
            LoadImageFile(wide);
            return;
        }
    }
}

static void DrawPreview(HDC hdc, GpGraphics *g) {
    /* fundo arredondado */
    GpPath * clip = roundpath(r_preview.x, r_preview.y, r_preview.w, r_preview.h, 12);
    GdipSetClipPath(g, clip, CombineModeReplace);

    GpBrush *bg = NULL;
    GdipCreateSolidFill((ARGB)(g_themeDark?0xFF171C25:0xFFE7EBF1), &bg);
    GdipFillRectangleI(g, bg, r_preview.x, r_preview.y, r_preview.w, r_preview.h);
    GdipDeleteBrush(bg);

    if (g_fitted) {
        UINT iw = 0, ih = 0;
        GdipGetImageWidth(g_fitted, &iw);
        GdipGetImageHeight(g_fitted, &ih);
        double scale = fmax((double)r_preview.w / iw, (double)r_preview.h / ih);
        int w = (int)ceil(iw * scale), h = (int)ceil(ih * scale);
        int x = r_preview.x + (r_preview.w - w) / 2;
        int y = r_preview.y + (r_preview.h - h) / 2;
        GdipSetInterpolationMode(g, InterpolationModeHighQualityBicubic);
        GdipDrawImageRectI(g, g_fitted, x, y, w, h);

        if (g_simulate) {
            GpBrush *panel = NULL;
            GdipCreateSolidFill((ARGB)0x780C0D13, &panel);
            GdipFillRectangleI(g, panel, r_preview.x, r_preview.y, r_preview.w, 26);
            GdipDeleteBrush(panel);
            GdipCreateSolidFill((ARGB)0x5A0A0B10, &panel);
            GdipFillRectangleI(g, panel, r_preview.x, r_preview.y + 26, 132, r_preview.h - 26);
            GdipDeleteBrush(panel);
            GdipCreateSolidFill((ARGB)0x6E464C62, &panel);
            for (int i = 0; i < 7; i++)
                GdipFillRectangleI(g, panel, r_preview.x + 16, r_preview.y + 48 + i * 22, i == 2 ? 96 : 74, 6);
            GdipDeleteBrush(panel);
            GdipCreateSolidFill((ARGB)0x82B4BACF, &panel);
            for (int i = 0; i < 5; i++)
                GdipFillRectangleI(g, panel, r_preview.x + 168, r_preview.y + 60 + i * 26, 230 - i * 22, 7);
            GdipDeleteBrush(panel);
            fillround(g, r_preview.x + 156, r_preview.y + r_preview.h - 58, r_preview.w - 186, 40, 10, (ARGB)0xAA161822);
            text(hdc, L"Pergunte qualquer coisa...", r_preview.x + 170, r_preview.y + r_preview.h - 52, 300, 28,
                 hFontSmall, 0xAABEC4DC, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        }

    } else {
        /* placeholder */
        int cx = r_preview.x + r_preview.w / 2, cy = r_preview.y + r_preview.h / 2 - 12;
        if (g_logo) GdipDrawImageRectI(g, g_logo, cx - 40, cy - 44, 80, 80);
        else {
            HPEN pen = CreatePen(PS_SOLID, 2, rgb(0x606680));
            HPEN oldp = (HPEN)SelectObject(hdc, pen);
            Rectangle(hdc, cx - 30, cy - 22, cx + 30, cy + 22);
            Ellipse(hdc, cx - 14, cy - 12, cx - 2, cy);
            MoveToEx(hdc, cx - 28, cy + 18, NULL); LineTo(hdc, cx - 8, cy - 4);
            MoveToEx(hdc, cx - 8, cy - 4, NULL); LineTo(hdc, cx + 5, cy + 9);
            MoveToEx(hdc, cx + 5, cy + 9, NULL); LineTo(hdc, cx + 27, cy + 18);
            SelectObject(hdc, oldp);
            DeleteObject(pen);
        }
        text(hdc, L"Arraste uma imagem aqui", cx - 150, cy + 42, 300, 22, hFontBold, C_TEXT, DT_CENTER | DT_SINGLELINE);
        text(hdc, L"ou clique para escolher  -  Ctrl+O", cx - 180, cy + 66, 360, 20, hFontSmall, C_MUTED, DT_CENTER | DT_SINGLELINE);
    }
    GdipResetClip(g);
    GdipDeletePath(clip);

    drawround(hdc, r_preview.x, r_preview.y, r_preview.w, r_preview.h, 12, rgb(C_BORDER));

    /* etiqueta PRÉVIA AO VIVO */
    fillround(g, r_preview.x + 16, r_preview.y + 14, 82, 24, 8, (ARGB)(g_themeDark?0xCC202630:0xCCFFFFFF));
    GpBrush *dot = NULL;
    GdipCreateSolidFill((ARGB)0xFF1AA778, &dot);
    GdipFillEllipseI(g, dot, r_preview.x + 27, r_preview.y + 21, 8, 8);
    GdipDeleteBrush(dot);
    text(hdc, L"PRÉVIA", r_preview.x + 40, r_preview.y + 14, 54, 24, hFontTiny, C_TEXT, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
}

static void DrawButton(HDC hdc, RectI r, const wchar_t *label, int color, int hovered) {
    GpPath * p = roundpath(r.x, r.y, r.w, r.h, 10);
    GpGraphics *g = NULL;
    GpBrush *b = NULL;
    GdipCreateFromHDC(hdc, &g);
    GdipCreateSolidFill((ARGB)(0xFF000000 | color), &b);
    GdipFillPath(g, b, p);
    GdipDeleteBrush(b);
    GdipDeleteGraphics(g);
    GdipDeletePath(p);
    if (hovered) drawround(hdc, r.x, r.y, r.w, r.h, 10, rgb(C_BORDER));
    text(hdc, label, r.x, r.y, r.w, r.h, hFontBold, color == C_SURF ? C_TEXT : 0xFFFFFF, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
}

static void DrawCard(HDC hdc, int x, int y, int w, const wchar_t *title, const wchar_t *value) {
    GpPath * p = roundpath(x, y, w, 50, 9);
    GpGraphics *g = NULL;
    GpBrush *b = NULL;
    GdipCreateFromHDC(hdc, &g);
    GdipCreateSolidFill((ARGB)0xFFFFFFFF, &b);
    GdipFillPath(g, b, p);
    GdipDeleteBrush(b);
    GdipDeleteGraphics(g);
    GdipDeletePath(p);
    drawround(hdc, x, y, w, 50, 9, rgb(C_BORDER));
    text(hdc, title, x + 12, y + 6, w - 20, 14, hFontTiny, C_MUTED, DT_LEFT | DT_SINGLELINE);
    text(hdc, value, x + 12, y + 24, w - 20, 20, hFontBold, C_CYAN, DT_LEFT | DT_SINGLELINE);
}

static void Paint(HDC hdc) {
    RECT rc; GetClientRect(g_hwnd,&rc);
    HBRUSH bg=CreateSolidBrush(rgb(C_BG)); FillRect(hdc,&rc,bg); DeleteObject(bg);
    GpGraphics *g=NULL; GdipCreateFromHDC(hdc,&g); GdipSetSmoothingMode(g,SmoothingModeAntiAlias);
    GpBrush *b=NULL;
    ARGB topSurface=(ARGB)(0xFF000000|C_BAR);
    ARGB panelSurface=(ARGB)(0xFF000000|C_SURF);
    ARGB controlSurface=(ARGB)(g_themeDark?0xFF242A35:0xFFF4F5F8);
    ARGB previewFrame=(ARGB)(g_themeDark?0xFF2B323E:0xFFDFE4EB);

    /* clean editor header */
    GdipCreateSolidFill(topSurface,&b); GdipFillRectangleI(g,b,0,0,W,62); GdipDeleteBrush(b);
    HPEN line=CreatePen(PS_SOLID,1,rgb(C_BORDER)), old=(HPEN)SelectObject(hdc,line);
    MoveToEx(hdc,0,61,NULL); LineTo(hdc,W,61); SelectObject(hdc,old); DeleteObject(line);
    /* Pontos estilo macOS à esquerda do ícone (iguais nos temas claro e escuro) */
    {
        ARGB lights[3] = { (ARGB)0xFFFF5F57, (ARGB)0xFFFEBC2E, (ARGB)0xFF28C840 };
        for (int i = 0; i < 3; i++) {
            int lx = 22 + i * 20;
            GdipCreateSolidFill(lights[i], &b);
            GdipFillEllipseI(g, b, lx, 25, 12, 12);
            GdipDeleteBrush(b);
            GpPen *lp = NULL;
            GdipCreatePen1((ARGB)0x33000000, 0.6f, UnitPixel, &lp);
            GdipDrawEllipseI(g, lp, lx, 25, 12, 12);
            GdipDeletePen(lp);
        }
    }
    if (g_logo) GdipDrawImageRectI(g, g_logo, 92, 15, 32, 32);
    else { fillround(g,92,15,32,32,10,(ARGB)0xFF6457E8); text(hdc,L"W",92,15,32,32,hFontBold,0xFFFFFF,DT_CENTER|DT_SINGLELINE|DT_VCENTER); }
    text(hdc,L"OPENCODE WALLPAPER",138,12,260,22,hFontBold,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    text(hdc,L"OPENCODE  /  PERSONALIZAÇÃO",138,34,280,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    wchar_t res[64]; wsprintfW(res,L"%d × %d",g_sw,g_sh);
    fillround(g,W-340,16,156,30,10,controlSurface);
    GdipCreateSolidFill((ARGB)0xFF1AA778,&b); GdipFillEllipseI(g,b,W-324,27,8,8); GdipDeleteBrush(b);
    text(hdc,res,W-307,16,110,30,hFontBold,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    fillround(g,r_theme.x,r_theme.y+2,r_theme.w,r_theme.h-4,10,controlSurface);
    if(!g_themeDark){
        GdipCreateSolidFill((ARGB)0xFFF2B84B,&b); GdipFillEllipseI(g,b,r_theme.x+17,r_theme.y+14,14,14); GdipDeleteBrush(b);
        HPEN sun=CreatePen(PS_SOLID,2,RGB(220,157,39)), os=(HPEN)SelectObject(hdc,sun);
        MoveToEx(hdc,r_theme.x+24,r_theme.y+7,NULL); LineTo(hdc,r_theme.x+24,r_theme.y+11);
        MoveToEx(hdc,r_theme.x+24,r_theme.y+31,NULL); LineTo(hdc,r_theme.x+24,r_theme.y+35);
        MoveToEx(hdc,r_theme.x+10,r_theme.y+21,NULL); LineTo(hdc,r_theme.x+14,r_theme.y+21);
        MoveToEx(hdc,r_theme.x+34,r_theme.y+21,NULL); LineTo(hdc,r_theme.x+38,r_theme.y+21);
        MoveToEx(hdc,r_theme.x+14,r_theme.y+11,NULL); LineTo(hdc,r_theme.x+17,r_theme.y+14);
        MoveToEx(hdc,r_theme.x+31,r_theme.y+28,NULL); LineTo(hdc,r_theme.x+34,r_theme.y+31);
        MoveToEx(hdc,r_theme.x+14,r_theme.y+31,NULL); LineTo(hdc,r_theme.x+17,r_theme.y+28);
        MoveToEx(hdc,r_theme.x+31,r_theme.y+14,NULL); LineTo(hdc,r_theme.x+34,r_theme.y+11);
        SelectObject(hdc,os); DeleteObject(sun);
    } else {
        GdipCreateSolidFill((ARGB)0xFFE7B95B,&b); GdipFillEllipseI(g,b,r_theme.x+15,r_theme.y+12,18,18); GdipDeleteBrush(b);
        GdipCreateSolidFill(topSurface,&b); GdipFillEllipseI(g,b,r_theme.x+23,r_theme.y+8,18,18); GdipDeleteBrush(b);
    }
    HPEN mp=CreatePen(PS_SOLID,2,rgb(C_MUTED)), oldp=(HPEN)SelectObject(hdc,mp);
    MoveToEx(hdc,r_min.x+14,r_min.y+21,NULL); LineTo(hdc,r_min.x+28,r_min.y+21);
    MoveToEx(hdc,r_close.x+15,r_close.y+15,NULL); LineTo(hdc,r_close.x+27,r_close.y+27);
    MoveToEx(hdc,r_close.x+27,r_close.y+15,NULL); LineTo(hdc,r_close.x+15,r_close.y+27);
    SelectObject(hdc,oldp); DeleteObject(mp);

    text(hdc,L"EDITOR DE FUNDO",104,82,270,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    text(hdc,L"Pré-visualização",104,101,500,34,hFontTitle,C_TEXT,DT_LEFT|DT_SINGLELINE);
    text(hdc,L"Ajusta a imagem e vê o resultado antes de aplicar.",104,132,650,18,hFontSmall,C_MUTED,DT_LEFT|DT_SINGLELINE);
    fillround(g,r_preview.x-5,r_preview.y-5,r_preview.w+10,r_preview.h+10,16,previewFrame);
    DrawPreview(hdc,g);
    if(g_source){
        const wchar_t *base=g_sourcePath, *q1=wcsrchr(g_sourcePath,L'\\'), *q2=wcsrchr(g_sourcePath,L'/');
        if(q1 && (!q2 || q1>q2)) base=q1+1; else if(q2) base=q2+1;
        text(hdc,base,104,535,500,20,hFontBold,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
        text(hdc,L"Imagem selecionada",104,554,300,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    } else {
        text(hdc,L"Nenhuma imagem selecionada",104,535,500,20,hFontBold,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
        text(hdc,L"Abre uma imagem ou arrasta-a para a área de pré-visualização.",104,554,650,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    }
    DrawButton(hdc,r_pick,L"Escolher imagem",C_ACCENT,g_hover==0);
    text(hdc,L"Ctrl+O",310,576,90,46,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE|DT_VCENTER);

    /* separate settings inspector */
    fillround(g,830,82,330,538,14,panelSurface); drawround(hdc,830,82,330,538,14,rgb(C_BORDER));
    text(hdc,L"AJUSTES",850,101,220,18,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    text(hdc,L"Aparência",850,124,260,28,hFontBold,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    line=CreatePen(PS_SOLID,1,rgb(C_BORDER)); old=(HPEN)SelectObject(hdc,line); MoveToEx(hdc,850,164,NULL); LineTo(hdc,1140,164); SelectObject(hdc,old); DeleteObject(line);
    text(hdc,L"ENQUADRAMENTO",850,177,250,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    fillround(g,r_mode.x,r_mode.y,r_mode.w,r_mode.h,10,controlSurface); drawround(hdc,r_mode.x,r_mode.y,r_mode.w,r_mode.h,10,rgb(C_BORDER));
    const wchar_t *modes[]={L"PREENCHER",L"AJUSTAR",L"ESTICAR",L"CENTRAR",L"LADRILHAR"};
    text(hdc,modes[g_mode],r_mode.x+14,r_mode.y+8,260,26,hFontBold,C_CYAN,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    text(hdc,L"Clica para alternar o enquadramento",r_mode.x+14,r_mode.y+37,264,18,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    text(hdc,L"TONALIDADE",850,291,250,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    fillround(g,r_toggle.x,r_toggle.y,r_toggle.w,r_toggle.h,10,controlSurface); drawround(hdc,r_toggle.x,r_toggle.y,r_toggle.w,r_toggle.h,10,rgb(C_BORDER));
    text(hdc,L"Escurecer para tema escuro",r_toggle.x+14,r_toggle.y,210,r_toggle.h,hFontSmall,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    fillround(g,r_toggle.x+248,r_toggle.y+15,28,18,9,g_dark?(ARGB)0xFF6457E8:(ARGB)0xFFD2D7E0);
    GdipCreateSolidFill((ARGB)0xFFFFFFFF,&b); GdipFillEllipseI(g,b,r_toggle.x+(g_dark?260:248),r_toggle.y+16,16,16); GdipDeleteBrush(b);
    text(hdc,L"SIMULAÇÃO",850,382,250,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    fillround(g,r_sim.x,r_sim.y,r_sim.w,r_sim.h,10,controlSurface); drawround(hdc,r_sim.x,r_sim.y,r_sim.w,r_sim.h,10,rgb(C_BORDER));
    fillround(g,r_sim.x+14,r_sim.y+16,18,18,5,g_simulate?(ARGB)0xFF6457E8:(ARGB)0xFFD2D7E0);
    if(g_simulate){ HPEN ck=CreatePen(PS_SOLID,2,rgb(0xFFFFFF)),op=(HPEN)SelectObject(hdc,ck); MoveToEx(hdc,r_sim.x+18,r_sim.y+25,NULL); LineTo(hdc,r_sim.x+22,r_sim.y+29); LineTo(hdc,r_sim.x+29,r_sim.y+20); SelectObject(hdc,op); DeleteObject(ck); }
    text(hdc,L"Simular interface do OpenCode",r_sim.x+44,r_sim.y,r_sim.w-54,r_sim.h,hFontSmall,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    text(hdc,L"SAÍDA",850,469,250,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE);
    wchar_t sourceSize[64], fit[80];
    if(g_source){UINT iw=0,ih=0;GdipGetImageWidth(g_source,&iw);GdipGetImageHeight(g_source,&ih);wsprintfW(sourceSize,L"%u × %u px",iw,ih);} else wcscpy(sourceSize,L"—");
    wsprintfW(fit,L"%d × %d px  /  PNG",g_sw,g_sh);
    fillround(g,850,493,138,75,10,controlSurface); fillround(g,998,493,142,75,10,controlSurface);
    text(hdc,L"ORIGINAL",862,501,120,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE); text(hdc,sourceSize,862,526,120,24,hFontBold,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    text(hdc,L"RESULTADO",1010,501,120,16,hFontTiny,C_MUTED,DT_LEFT|DT_SINGLELINE); text(hdc,fit,1010,526,122,24,hFontBold,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);

    /* footer keeps the status and primary actions out of the canvas */
    GdipCreateSolidFill(topSurface,&b); GdipFillRectangleI(g,b,0,642,W,118); GdipDeleteBrush(b);
    line=CreatePen(PS_SOLID,1,rgb(C_BORDER)); old=(HPEN)SelectObject(hdc,line); MoveToEx(hdc,0,642,NULL); LineTo(hdc,W,642); SelectObject(hdc,old); DeleteObject(line);
    GdipCreateSolidFill((ARGB)(0xFF000000|(g_statusError?C_BAD:C_GOOD)),&b); GdipFillEllipseI(g,b,106,690,9,9); GdipDeleteBrush(b);
    wchar_t sw[300]; MultiByteToWideChar(CP_UTF8,0,g_status,-1,sw,300); text(hdc,sw,124,675,670,40,hFontSmall,C_TEXT,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    DrawButton(hdc,r_apply,L"Aplicar fundo",C_GOOD,g_hover==1);
    DrawButton(hdc,r_remove,L"Remover",C_SURF,g_hover==2);

    /* slideshow */
    fillround(g, r_slides.x, r_slides.y, r_slides.w, r_slides.h, 10,
              (ARGB)(g_slideshow ? 0xFF6457E8 : controlSurface));
    drawround(hdc, r_slides.x, r_slides.y, r_slides.w, r_slides.h, 10, rgb(C_BORDER));
    {
        wchar_t slideLabel[128];
        if (g_slideshow) {
            if (g_slideSelCount)
                wsprintfW(slideLabel, L"SLIDESHOW  %d IMG  -  %ds", g_slideSelCount, g_interval);
            else
                wsprintfW(slideLabel, L"SLIDESHOW ATIVO  -  %ds", g_interval);
        } else {
            wcscpy(slideLabel, L"SLIDESHOW DESLIGADO");
        }
        text(hdc, slideLabel, r_slides.x, r_slides.y, r_slides.w, r_slides.h,
             hFontBold, C_TEXT, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    }

    /* notificação rica */
    if (g_toastEnd && g_toastTitle[0] && (int)GetTickCount() < g_toastEnd && r_toast.w > 0) {
        ARGB toastBg  = (ARGB)(0xFF000000 | (g_themeDark ? 0x1B1F2B : 0xFFFFFF));
        ARGB toastShadow = g_themeDark ? (ARGB)0x2A6457E8 : (ARGB)0x18000000;
        ARGB toastBar = g_themeDark ? (ARGB)0xFF2C3242 : (ARGB)0xFFE2E6ED;
        fillround(g, r_toast.x - 4, r_toast.y - 4, r_toast.w + 8, r_toast.h + 8, 14, toastShadow);
        fillround(g, r_toast.x, r_toast.y, r_toast.w, r_toast.h, 12, toastBg);
        drawround(hdc, r_toast.x, r_toast.y, r_toast.w, r_toast.h, 12, rgb(g_themeDark ? C_ACCENT : C_BORDER));
        fillround(g, r_toast.x, r_toast.y, 6, r_toast.h, 3,
                  (ARGB)(g_toastKind == 2 ? 0xFFF47E7E : g_toastKind == 1 ? 0xFF5ECDD8 : 0xFF5CD39E));

        if (g_logo) GdipDrawImageRectI(g, g_logo, r_toast.x + 16, r_toast.y + 14, 44, 44);

        text(hdc, g_toastTitle, r_toast.x + 72, r_toast.y + 12, r_toast.w - 90, 22,
             hFontBold, C_TEXT, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        text(hdc, g_toastMsg, r_toast.x + 72, r_toast.y + 34, r_toast.w - 90, 24,
             hFontSmall, C_MUTED, DT_LEFT | DT_SINGLELINE | DT_VCENTER);

        int total = 5200, left = g_toastEnd - (int)GetTickCount();
        if (left < 0) left = 0;
        int barW = (int)((long long)(r_toast.w - 24) * left / total);
        fillround(g, r_toast.x + 12, r_toast.y + r_toast.h - 10, r_toast.w - 24, 4, 2, toastBar);
        if (barW > 0) fillround(g, r_toast.x + 12, r_toast.y + r_toast.h - 10, barW, 4, 2, (ARGB)0xFF7060F8);
    }

    GdipDeleteGraphics(g); drawround(hdc,0,0,W-1,H-1,16,rgb(C_BORDER));
}
static int HitTest(int x, int y) {
    if (inside(r_pick, x, y)) return 0;
    if (inside(r_apply, x, y)) return 1;
    if (inside(r_remove, x, y)) return 2;
    if (inside(r_mode, x, y)) return 3;
    if (inside(r_toggle, x, y)) return 4;
    if (inside(r_sim, x, y)) return 5;
    if (inside(r_theme, x, y)) return 6;
    if (inside(r_min, x, y)) return 7;
    if (inside(r_close, x, y)) return 8;
    if (inside(r_preview, x, y)) return 9;
    if (inside(r_slides, x, y)) return 10;
    return -1;
}

static RectI HoverRect(int idx) {
    RectI empty = {0, 0, 0, 0};
    if (idx == 0) return r_pick;
    if (idx == 1) return r_apply;
    if (idx == 2) return r_remove;
    if (idx == 3) return r_mode;
    if (idx == 4) return r_toggle;
    if (idx == 5) return r_sim;
    if (idx == 6) return r_theme;
    if (idx == 7) return r_min;
    if (idx == 8) return r_close;
    if (idx == 9) return r_preview;
    if (idx == 10) return r_slides;
    return empty;
}

static void ApplyThemeRule(void) {
    if (!g_themeSync || g_historyCount == 0) return;
    int dark = g_winThemeDark >= 0 ? g_winThemeDark : g_themeDark;
    int idx = dark ? (g_historyCount * 2) / 3 : 0;
    if (idx >= g_historyCount) idx = g_historyCount - 1;
    if (idx < 0) idx = 0;
    LoadImageFile(g_history[idx]);
    SaveFitted();
}

static void ApplyTimeRule(void) {
    if (!g_timeRules || g_historyCount == 0) return;
    SYSTEMTIME st;
    GetLocalTime(&st);
    int idx = st.wHour < 12 ? 0 : (st.wHour < 18 ? g_historyCount / 3 : (g_historyCount * 2) / 3);
    if (idx >= g_historyCount) idx = g_historyCount - 1;
    LoadImageFile(g_history[idx]);
    SaveFitted();
}

static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_hwnd = h;
        g_hInst = (HINSTANCE)GetWindowLongPtr(h, GWLP_HINSTANCE);
        if (g_hotkey) RegisterHotKey(h, 1, MOD_CONTROL | MOD_ALT, 'W');
        SetTimer(h, 5, 2000, NULL);
        DragAcceptFiles(h, TRUE);
        SetWindowRgn(h, CreateRoundRectRgn(0, 0, W + 1, H + 1, 36, 36), TRUE);
        ZeroMemory(&g_nid, sizeof(g_nid));
        g_nid.cbSize = sizeof(g_nid);
        g_nid.hWnd = h;
        g_nid.uID = 1;
        g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
        g_nid.uCallbackMessage = WM_APP_TRAY;
        g_nid.hIcon = LoadIconW(g_hInst, MAKEINTRESOURCE(1));
        wcscpy(g_nid.szTip, L"OpenCode Wallpaper");
        Shell_NotifyIconW(NIM_ADD, &g_nid);
        LoadSaved();
        ApplyTimeRule();
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(h, &ps);
        RECT rc;
        GetClientRect(h, &rc);

        /* duplo buffer: desenha tudo fora da tela e copia de uma vez (sem piscar) */
        HDC mem = CreateCompatibleDC(hdc);
        HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
        HBITMAP old = (HBITMAP)SelectObject(mem, bmp);
        Paint(mem);
        BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);

        EndPaint(h, &ps);
        return 0;
    }

    case WM_NCHITTEST: {
        POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        ScreenToClient(h, &pt);
        if (pt.y < 62 && HitTest(pt.x, pt.y) < 0) return HTCAPTION;
        return DefWindowProc(h, msg, wParam, lParam);
    }

    case WM_MOUSEMOVE: {
        int idx = HitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        if (idx != g_hover) {
            RectI a = HoverRect(g_hover), b = HoverRect(idx);
            if (a.w > 0) { RECT rc = {a.x, a.y, a.x + a.w, a.y + a.h}; InvalidateRect(h, &rc, FALSE); }
            if (b.w > 0) { RECT rc = {b.x, b.y, b.x + b.w, b.y + b.h}; InvalidateRect(h, &rc, FALSE); }
            g_hover = idx;
        }
        return 0;
    }

    case WM_APP_TRAY: {
        if (lParam == WM_LBUTTONDBLCLK) {
            ShowWindow(h, SW_RESTORE);
            SetForegroundWindow(h);
            return 0;
        }
        if (lParam != WM_RBUTTONUP && lParam != WM_CONTEXTMENU) return 0;

        POINT pt;
        GetCursorPos(&pt);
        HMENU menu = CreatePopupMenu();
        AppendMenuW(menu, MF_STRING, ID_TRAY_EXIT, L"Sair");

        SetForegroundWindow(h);
        UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, h, NULL);
        DestroyMenu(menu);

        if (cmd == ID_TRAY_EXIT) PostQuitMessage(0);
        return 0;
    }

    case WM_APP_VIDEO_DONE: {
        VideoJob *job = (VideoJob *)lParam;
        g_converting = 0;
        if (wParam) {
            if (SetPreviewFrom(g_animFile)) {
                wcsncpy(g_sourcePath, g_animFile, MAX_PATH - 1);
                g_sourcePath[MAX_PATH - 1] = 0;
                WriteUtf8File(g_sourceFile, g_sourcePath);
                AddHistory(g_sourcePath);
                strcpy(g_status, g_applyPending ? "Vídeo aplicado." : "Animação pronta. Clique em Aplicar fundo.");
                g_statusError = 0;
                if (g_applyPending) {
                    g_applyPending = 0;
                    SaveFitted();
                    ShowToast(L"Tema atualizado", L"Personalizada — vídeo aplicado ao OpenCode.", 0);
                    NotifyWindows(L"Tema atualizado", L"Personalizada — fundo aplicado.");
                }
            }
        } else {
            strcpy(g_status, "Não foi possível converter o vídeo.");
            g_statusError = 1;
            g_applyPending = 0;
        }
        if (job) free(job);
        InvalidateRect(h, NULL, FALSE);
        return 0;
    }

    case WM_HOTKEY:
        if (wParam == 1) { ShowWindow(h, SW_RESTORE); SetForegroundWindow(h); }
        return 0;

    case WM_TIMER:
        if (wParam == 5) {
            if (g_themeWasDark < 0) g_themeWasDark = g_winThemeDark;
            else if (g_winThemeDark >= 0 && g_themeWasDark != g_winThemeDark) {
                g_themeWasDark = g_winThemeDark;
                ApplyThemeRule();
                ShowToast(L"Tema do Windows", g_themeDark ? L"Fundo escuro aplicado." : L"Fundo claro aplicado.", 1);
            }
            return 0;
        }
        if (wParam == 3 && g_slideshow && g_historyCount > 1) {
            int ids[10], n = 0;
            if (g_slideSelCount > 0) {
                for (int i = 0; i < g_historyCount && n < 10; i++)
                    if (g_slideSel[i]) ids[n++] = i;
            } else {
                for (int i = 0; i < g_historyCount && n < 10; i++) ids[n++] = i;
            }
            if (n < 2) return 0;
            g_slideTick++;
            if (g_slideTick >= g_interval) {
                g_slideTick = 0;
                static int slidePos = 0;
                if (g_shuffle) slidePos = rand() % n;
                else slidePos = (slidePos + 1) % n;
                LoadImageFile(g_history[ids[slidePos]]);
                SaveFitted();
                ShowToast(L"Slideshow", L"Nova imagem selecionada aplicada.", 1);
            }
        }
        if (wParam == 2) {
            if (!g_toastEnd) { KillTimer(h, 2); return 0; }
            if ((int)GetTickCount() >= g_toastEnd) {
                g_toastEnd = 0;
                g_toastTitle[0] = 0;
                g_toastMsg[0] = 0;
                KillTimer(h, 2);
            }
            InvalidateRect(h, NULL, FALSE);
        }
        return 0;

    case WM_LBUTTONDOWN: {
        int x = GET_X_LPARAM(lParam), y = GET_Y_LPARAM(lParam);
        if (g_toastEnd && inside(r_toast, x, y)) {
            g_toastEnd = 0;
            g_toastTitle[0] = 0;
            g_toastMsg[0] = 0;
            KillTimer(h, 2);
            InvalidateRect(h, NULL, FALSE);
            return 0;
        }
        int idx = HitTest(x, y);
        if (idx == 0) Pick();
        else if (idx == 1) Apply();
        else if (idx == 2) Remove();
        else if (idx == 3) {
            g_mode = (g_mode + 1) % 5;
            Refit();
            const wchar_t *modes[] = {L"PREENCHER", L"AJUSTAR", L"ESTICAR", L"CENTRAR", L"LADRILHAR"};
            wsprintfW(statusw_global, L"Modo de ajuste: %s", modes[g_mode]);
            WideCharToMultiByte(CP_UTF8, 0, statusw_global, -1, g_status, 256, NULL, NULL);
            g_statusError = 0;
            ShowToast(L"Enquadramento", statusw_global, 1);
            InvalidateRect(h, NULL, FALSE);
        }
        else if (idx == 4) {
            g_darkLevel = (g_darkLevel + 1) % 4;
            g_dark = g_darkLevel > 0;
            Refit();
            SaveSettings();
            static const wchar_t *levels[] = {L"Sem escurecimento", L"Escurecimento leve", L"Escurecimento médio", L"Escurecimento forte"};
            strcpy(g_status, "Nível de escurecimento alterado.");
            g_statusError = 0;
            ShowToast(L"Tonalidade", levels[g_darkLevel], 1);
            InvalidateRect(h, NULL, FALSE);
        }
        else if (idx == 5) { g_simulate = !g_simulate; InvalidateRect(h, NULL, FALSE); }
        else if (idx == 6) {
            g_themeDark = !g_themeDark;
            strcpy(g_status, g_themeDark ? "Tema escuro ativado." : "Tema claro ativado.");
            g_statusError = 0;
            ShowToast(L"Tema da interface", g_themeDark ? L"Modo escuro ativado." : L"Modo claro ativado.", 1);
            InvalidateRect(h, NULL, FALSE);
        }
        else if (idx == 7) ShowWindow(h, SW_MINIMIZE);
        else if (idx == 8) PostQuitMessage(0);
        else if (idx == 9) Pick();
        else if (idx == 10) {
            g_slideshow = !g_slideshow;
            g_slideTick = 0;
            if (g_slideshow) SetTimer(h, 3, 1000, NULL);
            else KillTimer(h, 3);
            ShowToast(g_slideshow ? L"Slideshow ativo" : L"Slideshow desligado",
                      g_slideshow ? L"Troca de imagem a cada 10 segundos." : L"Fundo mantido.",
                      1);
            InvalidateRect(h, NULL, FALSE);
        }
        return 0;
    }

    case WM_RBUTTONDOWN: {
        int x = GET_X_LPARAM(lParam), y = GET_Y_LPARAM(lParam);
        if (!inside(r_slides, x, y)) return 0;

        POINT pt;
        GetCursorPos(&pt);
        HMENU menu = CreatePopupMenu();

        /* Intervalo */
        HMENU mInterval = CreateMenu();
        static const int intervals[4] = {5, 10, 30, 60};
        for (int i = 0; i < 4; i++) {
            wchar_t label[32];
            wsprintfW(label, L"%d segundos", intervals[i]);
            AppendMenuW(mInterval, MF_STRING | (g_interval == intervals[i] ? MF_CHECKED : MF_UNCHECKED),
                        ID_INTERVAL_BASE + i, label);
        }
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)mInterval, L"Intervalo");

        /* Ordem */
        HMENU mOrder = CreateMenu();
        AppendMenuW(mOrder, MF_STRING | (g_shuffle ? MF_UNCHECKED : MF_CHECKED), ID_MNU_ORDER, L"Sequencial");
        AppendMenuW(mOrder, MF_STRING | (g_shuffle ? MF_CHECKED : MF_UNCHECKED), 602, L"Aleatório");
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)mOrder, L"Ordem");

        /* Vídeo */
        HMENU mVideo = CreateMenu();
        static const int fpsList[6] = {5, 8, 12, 16, 20, 30};
        for (int i = 0; i < 6; i++) {
            wchar_t label[32];
            wsprintfW(label, L"%d fps", fpsList[i]);
            AppendMenuW(mVideo, MF_STRING | (g_videoFps == fpsList[i] ? MF_CHECKED : MF_UNCHECKED),
                        ID_FPS_BASE + i, label);
        }
        AppendMenuW(mVideo, MF_SEPARATOR, 0, NULL);
        static const int scaleList[4] = {480, 720, 960, 1280};
        for (int i = 0; i < 4; i++) {
            wchar_t label[48];
            wsprintfW(label, L"Largura %d px", scaleList[i]);
            AppendMenuW(mVideo, MF_STRING | (g_videoScale == scaleList[i] ? MF_CHECKED : MF_UNCHECKED),
                        ID_SCALE_BASE + i, label);
        }
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)mVideo, L"Vídeo");

        /* Opções */
        HMENU mOpt = CreateMenu();
        AppendMenuW(mOpt, MF_STRING | (g_startMin ? MF_CHECKED : MF_UNCHECKED), ID_OPT_MIN, L"Iniciar minimizado");
        AppendMenuW(mOpt, MF_STRING | (g_hotkey ? MF_CHECKED : MF_UNCHECKED), ID_OPT_HOTKEY, L"Atalho Ctrl+Alt+W");
        AppendMenuW(mOpt, MF_STRING | (g_timeRules ? MF_CHECKED : MF_UNCHECKED), ID_OPT_TIME, L"Fundo por horário");
        AppendMenuW(mOpt, MF_STRING | (g_themeSync ? MF_CHECKED : MF_UNCHECKED), ID_OPT_THEMESYNC, L"Seguir tema do Windows");
        AppendMenuW(mOpt, MF_SEPARATOR, 0, NULL);
        AppendMenuW(mOpt, MF_STRING, ID_OPT_CHANGELOG, L"Log de alterações");
        AppendMenuW(mOpt, MF_STRING, ID_OPT_ROLLBACK, L"Reverter versão anterior");
        AppendMenuW(mOpt, MF_STRING, ID_OPT_UNINSTALL, L"Desinstalar");
        AppendMenuW(mOpt, MF_STRING, ID_OPT_REPAIR, L"Reparar instalação");
        AppendMenuW(mOpt, MF_STRING, ID_OPT_FOLDER, L"Abrir pasta de fundos");
        AppendMenuW(mOpt, MF_STRING, ID_OPT_COPY, L"Copiar caminho da imagem");
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)mOpt, L"Opções");

        /* Saturação */
        HMENU mSat = CreateMenu();
        static const int sats[4] = {50, 100, 150, 200};
        for (int i = 0; i < 4; i++) {
            wchar_t label[32];
            wsprintfW(label, L"%d%%", sats[i]);
            AppendMenuW(mSat, MF_STRING | ((int)(g_saturation * 100) == sats[i] ? MF_CHECKED : MF_UNCHECKED),
                        ID_SAT_BASE + i, label);
        }
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)mSat, L"Saturação");

        /* Remover do histórico */
        HMENU mRemove = CreateMenu();
        for (int i = 0; i < g_historyCount; i++) {
            const wchar_t *name = wcsrchr(g_history[i], L'\\');
            name = name ? name + 1 : g_history[i];
            AppendMenuW(mRemove, MF_STRING, ID_REMOVE_BASE + i, name);
        }
        if (g_historyCount == 0) AppendMenuW(mRemove, MF_STRING | MF_DISABLED, 0, L"(vazio)");
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)mRemove, L"Remover do histórico");

        AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
        AppendMenuW(menu, MF_STRING, 500, L"Selecionar todas");
        AppendMenuW(menu, MF_STRING, 501, L"Limpar seleção");
        AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
        for (int i = 0; i < g_historyCount; i++) {
            const wchar_t *name = wcsrchr(g_history[i], L'\\');
            name = name ? name + 1 : g_history[i];
            AppendMenuW(menu, MF_STRING | (g_slideSel[i] ? MF_CHECKED : MF_UNCHECKED), ID_TRAY_HIST + i, name);
        }

        SetForegroundWindow(h);
        UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, h, NULL);
        DestroyMenu(menu);

        wchar_t msg[160] = L"";
        if (cmd >= ID_INTERVAL_BASE && cmd < ID_INTERVAL_BASE + 4) {
            g_interval = intervals[cmd - ID_INTERVAL_BASE];
            wsprintfW(msg, L"Intervalo: %d segundos.", g_interval);
        } else if (cmd == ID_MNU_ORDER || cmd == 602) {
            g_shuffle = (cmd == 602);
            wcscpy(msg, g_shuffle ? L"Ordem aleatória." : L"Ordem sequencial.");
        } else if (cmd >= ID_FPS_BASE && cmd < ID_FPS_BASE + 6) {
            g_videoFps = fpsList[cmd - ID_FPS_BASE];
            wsprintfW(msg, L"Vídeo: %d fps.", g_videoFps);
        } else if (cmd >= ID_SCALE_BASE && cmd < ID_SCALE_BASE + 4) {
            g_videoScale = scaleList[cmd - ID_SCALE_BASE];
            wsprintfW(msg, L"Vídeo: largura %d px.", g_videoScale);
        } else if (cmd == ID_OPT_MIN) {
            g_startMin = !g_startMin;
            wcscpy(msg, g_startMin ? L"Iniciar minimizado ativado." : L"Iniciar minimizado desativado.");
        } else if (cmd == ID_OPT_HOTKEY) {
            g_hotkey = !g_hotkey;
            if (g_hotkey) RegisterHotKey(h, 1, MOD_CONTROL | MOD_ALT, 'W');
            else UnregisterHotKey(h, 1);
            wcscpy(msg, g_hotkey ? L"Atalho Ctrl+Alt+W ativado." : L"Atalho desativado.");
        } else if (cmd == ID_OPT_TIME) {
            g_timeRules = !g_timeRules;
            if (g_timeRules) ApplyTimeRule();
            wcscpy(msg, g_timeRules ? L"Fundo por horário ativado." : L"Fundo por horário desativado.");
        } else if (cmd == ID_OPT_THEMESYNC) {
            g_themeSync = !g_themeSync;
            if (g_themeSync) ApplyThemeRule();
            wcscpy(msg, g_themeSync ? L"Sincronização com tema ativada." : L"Sincronização desativada.");
        } else if (cmd >= ID_SAT_BASE && cmd < ID_SAT_BASE + 4) {
            static const int sats[4] = {50, 100, 150, 200};
            g_saturation = (REAL)sats[cmd - ID_SAT_BASE] / 100.0f;
            Refit();
            wsprintfW(msg, L"Saturação: %d%%.", sats[cmd - ID_SAT_BASE]);
        } else if (cmd == ID_OPT_CHANGELOG) {
            MessageBoxW(h,
                L"1.0.0 - Versão inicial\n"
                L"1.1 - WebP animado,e GIF e slideshow\n"
                L"1.2 - Vídeo MP4 via ffmpeg\n"
                L"1.3 - Opções avançadas, tema e diagnóstico",
                L"Log de alterações", MB_OK | MB_ICONINFORMATION);
        } else if (cmd == ID_OPT_ROLLBACK) {
            wchar_t self[MAX_PATH], old[MAX_PATH], back[MAX_PATH];
            GetModuleFileNameW(NULL, self, MAX_PATH);
            wcsncpy(old, self, MAX_PATH - 8); old[MAX_PATH - 8] = 0;
            wcsncat(old, L".old", MAX_PATH - wcslen(old) - 1);
            wcsncpy(back, self, MAX_PATH - 12); back[MAX_PATH - 12] = 0;
            wcsncat(back, L".rollback", MAX_PATH - wcslen(back) - 1);
            if (FileExistsW(old)) {
                DeleteFileW(back);
                if (MoveFileW(self, back) && MoveFileW(old, self)) {
                    MessageBoxW(h, L"Versão anterior restaurada. O exe vai terminar.",
                                L"Reverter", MB_OK | MB_ICONINFORMATION);
                    PostQuitMessage(0);
                } else wcscpy(msg, L"Não foi possível reverter.");
            } else wcscpy(msg, L"Não existe versão anterior.");
        } else if (cmd == ID_OPT_UNINSTALL) {
            const wchar_t *names[] = {L"CONFIG", L"APPDATA"};
            wchar_t dirs2[2][MAX_PATH];
            wchar_t home[MAX_PATH], appdata[MAX_PATH];
            GetEnvironmentVariableW(L"XDG_CONFIG_HOME", home, MAX_PATH);
            JoinPath(dirs2[0], home, L"opencode");
            GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH);
            JoinPath(dirs2[1], appdata, L"opencode");
            (void)names;
            for (int i = 0; i < 2; i++) {
                wchar_t cfg[MAX_PATH];
                JoinPath(cfg, dirs2[i], L"opencode.json");
                FILE *f = _wfopen(cfg, L"rb");
                if (!f) continue;
                char json[16384];
                size_t n = fread(json, 1, sizeof(json) - 1, f);
                fclose(f);
                json[n] = 0;
                char *p = strstr(json, "WallpaperOpenCode");
                if (p) {
                    char *a = p;
                    while (a > json && *a != '"') a--;
                    char *b = strchr(a + 1, '"');
                    if (*a == '"' && b && b > a + 1) {
                        size_t pre = (size_t)(a - json);
                        size_t rest = strlen(json) - (size_t)(b - json) - 1;
                        char out[20000];
                        memcpy(out, json, pre);
                        memcpy(out + pre, b + 1, rest + 1);
                        FILE *o = _wfopen(cfg, L"wb");
                        if (o) { fwrite(out, 1, strlen(out), o); fclose(o); }
                    }
                }
            }
            wcscpy(msg, L"Plugin removido da config. Pode apagar a pasta manualmente.");
        } else if (cmd == ID_OPT_REPAIR) {
            ResolveLocations();
            wcscpy(msg, L"Instalação reparada.");
        } else if (cmd == ID_OPT_FOLDER) {
            ShellExecuteW(NULL, L"open", g_pluginDir, NULL, NULL, SW_SHOWNORMAL);
            wcscpy(msg, L"Pasta aberta.");
        } else if (cmd == ID_OPT_COPY) {
            if (OpenClipboard(h)) {
                EmptyClipboard();
                HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, (wcslen(g_sourcePath) + 1) * sizeof(wchar_t));
                if (hg) {
                    wchar_t *dst = (wchar_t *)GlobalLock(hg);
                    wcscpy(dst, g_sourcePath);
                    GlobalUnlock(hg);
                    SetClipboardData(CF_UNICODETEXT, hg);
                }
                CloseClipboard();
            }
            wcscpy(msg, L"Caminho copiado.");
        } else if (cmd == 500) {
            g_slideSelCount = g_historyCount;
            for (int i = 0; i < g_historyCount; i++) g_slideSel[i] = 1;
            wsprintfW(msg, L"%d imagens selecionadas.", g_slideSelCount);
        } else if (cmd == 501) {
            g_slideSelCount = 0;
            for (int i = 0; i < 10; i++) g_slideSel[i] = 0;
            wcscpy(msg, L"Seleção limpa — usa todas.");
        } else if (cmd >= ID_TRAY_HIST && cmd < ID_TRAY_HIST + g_historyCount) {
            int i = cmd - ID_TRAY_HIST;
            if (g_slideSel[i]) { g_slideSel[i] = 0; g_slideSelCount--; }
            else if (g_slideSelCount < 10) { g_slideSel[i] = 1; g_slideSelCount++; }
            wsprintfW(msg, L"%d imagem(ns) selecionada(s).", g_slideSelCount);
        } else if (cmd >= ID_REMOVE_BASE && cmd < ID_REMOVE_BASE + g_historyCount) {
            int idx = cmd - ID_REMOVE_BASE;
            for (int i = idx; i < g_historyCount - 1; i++) {
                wcsncpy(g_history[i], g_history[i + 1], MAX_PATH - 1);
                g_history[i][MAX_PATH - 1] = 0;
                g_slideSel[i] = g_slideSel[i + 1];
            }
            g_historyCount--;
            if (g_slideSel[idx]) g_slideSelCount--;
            SaveHistoryFile();
            wcscpy(msg, L"Removido do histórico.");
        }

        SaveSettings();
        if (msg[0]) ShowToast(L"Opções", msg, 1);
        InvalidateRect(h, NULL, FALSE);
        return 0;
    }

    case WM_DROPFILES: {
        HDROP drop = (HDROP)wParam;
        wchar_t file[MAX_PATH];
        if (DragQueryFileW(drop, 0, file, MAX_PATH)) LoadImageFile(file);
        DragFinish(drop);
        return 0;
    }

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) PostQuitMessage(0);
        else if (wParam == VK_RETURN) Apply();
        else if (wParam == 'O' && (GetKeyState(VK_CONTROL) & 0x8000)) Pick();
        else if (wParam == 'S') {
            g_slideshow = !g_slideshow;
            g_slideTick = 0;
            if (g_slideshow) SetTimer(h, 3, 1000, NULL); else KillTimer(h, 3);
            wchar_t tmp[96];
            wsprintfW(tmp, L"Troca de imagem a cada %d segundos.", g_interval);
            ShowToast(g_slideshow ? L"Slideshow ativo" : L"Slideshow desligado",
                      g_slideshow ? tmp : L"Fundo mantido.", 1);
        }
        else if (wParam == 'H' && g_historyCount > 0) {
            static int histCursor = 0;
            histCursor = (histCursor + 1) % g_historyCount;
            LoadImageFile(g_history[histCursor]);
            SaveFitted();
            ShowToast(L"Histórico", L"Imagem anterior aplicada.", 1);
        }
        else if (wParam == 'F') ShellExecuteW(NULL, L"open", g_pluginDir, NULL, NULL, SW_SHOWNORMAL);
        else if (wParam == 'C') {
            if (OpenClipboard(h)) {
                EmptyClipboard();
                HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, (wcslen(g_sourcePath) + 1) * sizeof(wchar_t));
                if (hg) {
                    wchar_t *dst = (wchar_t *)GlobalLock(hg);
                    wcscpy(dst, g_sourcePath);
                    GlobalUnlock(hg);
                    SetClipboardData(CF_UNICODETEXT, hg);
                }
                CloseClipboard();
            }
            ShowToast(L"Copiado", L"Caminho da imagem na área de transferência.", 1);
        }
        else if (wParam == 'R') {
            ResolveLocations();
            ShowToast(L"Reparado", L"Instalação e config verificadas.", 0);
        }
        else if (wParam == 'I') {
            wchar_t info[256];
            wsprintfW(info, L"Janela %d x %d  -  %d imagens no histórico  -  fundo %s",
                      g_sw, g_sh, g_historyCount, g_animated ? L"animado" : L"estático");
            ShowToast(L"Diagnóstico", info, 1);
        }
        return 0;

    case WM_DESTROY:
        KillTimer(h, 5);
        if (g_hotkey) UnregisterHotKey(h, 1);
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        if (g_toastEnd) KillTimer(h, 2);
        if (g_source) GdipDisposeImage(g_source);
        if (g_sourcePixels) CoTaskMemFree(g_sourcePixels);
        if (g_fitted) GdipDisposeImage(g_fitted);
        if (g_logo) GdipDisposeImage(g_logo);
        GdiplusShutdown(g_gdi);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(h, msg, wParam, lParam);
}

static void DetectWindowsTheme(void) {
    HKEY key = NULL;
    DWORD value = 1, type = 0, size = sizeof(value);
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            0, KEY_READ, &key) == ERROR_SUCCESS) {
        LONG status = RegQueryValueExW(key, L"AppsUseLightTheme", NULL, &type, (BYTE *)&value, &size);
        if (status != ERROR_SUCCESS || type != REG_DWORD) {
            size = sizeof(value); type = 0;
            status = RegQueryValueExW(key, L"SystemUsesLightTheme", NULL, &type, (BYTE *)&value, &size);
        }
        if (status == ERROR_SUCCESS && type == REG_DWORD)
            g_themeDark = value == 0;
            g_winThemeDark = g_themeDark;
        RegCloseKey(key);
    }
}

/* ---------- recursos embutidos (exe unico) ---------- */
static int ExtractResource(const wchar_t *name, const wchar_t *target) {
    HRSRC res = FindResourceW(NULL, name, RT_RCDATA);
    if (!res) return 0;
    DWORD size = SizeofResource(NULL, res);
    HGLOBAL mem = LoadResource(NULL, res);
    void *data = mem ? LockResource(mem) : NULL;
    if (!data || !size) return 0;
    HANDLE f = CreateFileW(target, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    DWORD put = 0;
    int ok = WriteFile(f, data, size, &put, NULL) && put == size;
    CloseHandle(f);
    return ok;
}

/* Extrai as dependências para a pasta de dados do utilizador, nunca ao lado do exe. */
static void ExtractEmbedded(const wchar_t *installDir) {
    wchar_t p[MAX_PATH];
    JoinPath(p, installDir, L"libwebp.dll");
    if (!FileExistsW(p)) ExtractResource(L"WEBP_DLL", p);
    JoinPath(p, installDir, L"libsharpyuv.dll");
    if (!FileExistsW(p)) ExtractResource(L"SHARPYUV_DLL", p);
    JoinPath(p, installDir, L"LEIA-ME.txt");
    if (!FileExistsW(p)) ExtractResource(L"GUIDE_TXT", p);
    JoinPath(p, installDir, L"logo.png");
    if (!FileExistsW(p)) ExtractResource(L"LOGO_PNG", p);
    JoinPath(p, installDir, L"package.json");
    if (!FileExistsW(p)) ExtractResource(L"PACKAGE_JSON", p);
    JoinPath(p, installDir, L"ffmpeg.exe");
    if (!FileExistsW(p)) ExtractResource(L"FFMPEG_EXE", p);

    wchar_t dist[MAX_PATH];
    JoinPath(dist, installDir, L"dist");
    CreateDirectoryW(dist, NULL);
    JoinPath(p, dist, L"gui-experimental.cjs");
    if (!FileExistsW(p)) ExtractResource(L"BUNDLE_JS", p);
}

/* ---------- atualizacao via GitHub ---------- */
static int JsonString(const char *json, const char *key, char *out, size_t cap) {
    char needle[128];
    _snprintf(needle, sizeof(needle) - 1, "\"%s\"", key);
    needle[sizeof(needle) - 1] = 0;
    char *p = strstr(json, needle);
    if (!p) return 0;
    p = strchr(p, ':');
    if (!p) return 0;
    while (*p && (*p == ':' || *p == ' ' || *p == '\t')) p++;
    if (*p != '"') return 0;
    p++;
    size_t n = 0;
    while (*p && *p != '"' && n + 1 < cap) { out[n++] = *p++; }
    out[n] = 0;
    return n > 0;
}

static char *HttpGet(const wchar_t *url, DWORD *outLen) {
    HINTERNET net = InternetOpenW(L"OpenCodeWallpaper-Updater", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
    if (!net) return NULL;
    DWORD to = 8000;
    InternetSetOptionW(net, INTERNET_OPTION_CONNECT_TIMEOUT, &to, sizeof(to));
    InternetSetOptionW(net, INTERNET_OPTION_RECEIVE_TIMEOUT, &to, sizeof(to));
    HINTERNET req = InternetOpenUrlW(net, url, NULL, 0,
        INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_PRAGMA_NOCACHE, 0);
    if (!req) { InternetCloseHandle(net); return NULL; }

    size_t cap = 65536, used = 0;
    char *buf = (char *)malloc(cap);
    if (!buf) { InternetCloseHandle(req); InternetCloseHandle(net); return NULL; }
    for (;;) {
        if (used + 8192 > cap) {
            cap *= 2;
            char *tmp = (char *)realloc(buf, cap);
            if (!tmp) break;
            buf = tmp;
        }
        DWORD got = 0;
        if (!InternetReadFile(req, buf + used, (DWORD)(cap - used - 1), &got) || got == 0) break;
        used += got;
    }
    buf[used] = 0;
    if (outLen) *outLen = used;
    InternetCloseHandle(req);
    InternetCloseHandle(net);
    return buf;
}

static int VersionNewer(const char *tag, const char *current) {
    const char *a = tag;
    while (*a == 'v' || *a == 'V' || *a == ' ') a++;
    while (*current == 'v' || *current == 'V' || *current == ' ') current++;
    return strcmp(a, current) > 0;
}

static void CheckForUpdates(void) {
    wchar_t repo[MAX_PATH] = UPDATE_REPO;
    GetEnvironmentVariableW(L"OPENCODE_WALLPAPER_REPO", repo, MAX_PATH);
    if (!repo[0] || wcsstr(repo, L"/") == NULL) return; /* sem repo configurado: nao procura */

    wchar_t url[1024];
    _snwprintf(url, 1023, L"https://api.github.com/repos/%s/releases/latest", repo);
    url[1023] = 0;
    DWORD n = 0;
    char *json = HttpGet(url, &n);
    if (!json) return;

    char tag[64] = "", asset[512] = "";
    if (!JsonString(json, "tag_name", tag, sizeof(tag))) { free(json); return; }
    if (!VersionNewer(tag, "1.0.0")) { free(json); return; }

    /* localizar o asset OpenCode Wallpaper.exe e o seu browser_download_url */
    char *p = json;
    int found = 0;
    while ((p = strstr(p, "Wallpaper.exe")) != NULL) {
        char *u = strstr(p, "browser_download_url");
        if (u && u - p < 600) {
            if (JsonString(u, "browser_download_url", asset, sizeof(asset))) { found = 1; break; }
        }
        p += 15;
    }
    free(json);
    if (!found || !asset[0]) return;

    wchar_t assetW[1024];
    MultiByteToWideChar(CP_UTF8, 0, asset, -1, assetW, 1024);
    DWORD bytes = 0;
    char *data = HttpGet(assetW, &bytes);
    if (!data || bytes < 2048) { free(data); return; }

    wchar_t newExe[MAX_PATH], curExe[MAX_PATH];
    GetModuleFileNameW(NULL, curExe, MAX_PATH);
    JoinPath(newExe, g_exeDir, L"OpenCode Wallpaper.new.exe");
    HANDLE f = CreateFileW(newExe, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f != INVALID_HANDLE_VALUE) {
        DWORD put = 0;
        WriteFile(f, data, bytes, &put, NULL);
        CloseHandle(f);
        if (put == bytes) {
            /* Renomear o exe em execução é permitido no Windows: troca atómica sem script nem cmd. */
            wchar_t oldExe[MAX_PATH];
            wcsncpy(oldExe, curExe, MAX_PATH - 8);
            oldExe[MAX_PATH - 8] = 0;
            wcsncat(oldExe, L".old", MAX_PATH - wcslen(oldExe) - 1);
            DeleteFileW(oldExe);
            if (MoveFileW(curExe, oldExe) && MoveFileW(newExe, curExe)) {
                ShellExecuteW(NULL, L"open", curExe, NULL, NULL, SW_SHOWNORMAL);
                PostQuitMessage(0);
            }
        }
    }
    free(data);
}

static int FileExistsW(const wchar_t *p) {
    return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
}

static int DirExistsW(const wchar_t *p) {
    DWORD a = GetFileAttributesW(p);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

/* O OpenCode não consegue carregar plugins de caminhos com espaços.
   Criamos uma junção sem espaços que aponta para a pasta "Wallpaper OpenCode". */
static void EnsureAlias(const wchar_t *alias, const wchar_t *target) {
    if (DirExistsW(alias)) return;
    wchar_t cmdline[2048];
    _snwprintf(cmdline, 2047, L"cmd.exe /c mklink /J \"%s\" \"%s\"", alias, target);
    cmdline[2047] = 0;
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);
    if (CreateProcessW(NULL, cmdline, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 5000);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

static void AddPluginEntry(const wchar_t *configFile, const wchar_t *pluginDir) {
    char json[16384];
    size_t n = 0;
    FILE *f = _wfopen(configFile, L"rb");
    if (f) { n = fread(json, 1, sizeof(json) - 1, f); fclose(f); }
    json[n] = 0;

    char entry[MAX_PATH * 2];
    wchar_t forward[MAX_PATH];
    wcsncpy(forward, pluginDir, MAX_PATH - 1);
    forward[MAX_PATH - 1] = 0;
    ToForward(forward);
    int m = WideCharToMultiByte(CP_UTF8, 0, forward, -1, entry, MAX_PATH * 2 - 1, NULL, NULL);
    if (m <= 0) return;
    entry[m] = 0;

    /* Já existe um array "plugins"? Atualizamos esse array em vez de criar outro. */
    char *pkey = strstr(json, "\"plugins\"");
    if (pkey) {
        char *open = strchr(pkey, '[');
        char *close = open ? strchr(open, ']') : NULL;
        if (open && close && close > open) {
            char body[16384];
            size_t blen = (size_t)(close - open - 1);
            if (blen >= sizeof(body)) blen = sizeof(body) - 1;
            memcpy(body, open + 1, blen);
            body[blen] = 0;

            /* normalizar aspas duplas deixadas por versões antigas */
            int normalized = 0;
            char *dq;
            while ((dq = strstr(body, "\"\"")) != NULL) {
                memmove(dq + 1, dq + 2, strlen(dq + 2) + 1);
                normalized = 1;
            }

            if (!strstr(body, entry)) {
                char newBody[16384];
                if (strstr(body, "opencode-wallpaper")) {
                    /* substituir o valor antigo do plugin */
                    char *k = strstr(body, "opencode-wallpaper");
                    char *st = k;
                    while (st > body && *st != '"') st--;
                    char *en = strchr(st + 1, '"');
                    if (*st == '"' && en && en > st + 1) {
                        _snprintf(newBody, sizeof(newBody) - 1, "%.*s\"%s\"%s",
                                  (int)(st + 1 - body), body, entry, en);
                        newBody[sizeof(newBody) - 1] = 0;
                    } else return;
                } else {
                    int emptyBody = 1;
                    for (char *q = body; *q; q++) if (!isspace((unsigned char)*q)) { emptyBody = 0; break; }
                    if (emptyBody) _snprintf(newBody, sizeof(newBody) - 1, "\"%s\"", entry);
                    else _snprintf(newBody, sizeof(newBody) - 1, "%s, \"%s\"", body, entry);
                    newBody[sizeof(newBody) - 1] = 0;
                }

                size_t prefix = (size_t)(open + 1 - json);
                size_t suffix = strlen(json) - (size_t)(close - json);
                char out[20000];
                if (prefix + strlen(newBody) + suffix + 2 < sizeof(out)) {
                    memcpy(out, json, prefix);
                    memcpy(out + prefix, newBody, strlen(newBody));
                    memcpy(out + prefix + strlen(newBody), close, suffix + 1);
                    FILE *o = _wfopen(configFile, L"wb");
                    if (o) { fwrite(out, 1, strlen(out), o); fclose(o); }
                }
            } else if (normalized) {
                size_t prefix = (size_t)(open + 1 - json);
                size_t suffix = strlen(json) - (size_t)(close - json);
                char out[20000];
                if (prefix + strlen(body) + suffix + 2 < sizeof(out)) {
                    memcpy(out, json, prefix);
                    memcpy(out + prefix, body, strlen(body));
                    memcpy(out + prefix + strlen(body), close, suffix + 1);
                    FILE *o = _wfopen(configFile, L"wb");
                    if (o) { fwrite(out, 1, strlen(out), o); fclose(o); }
                }
            }
            return;
        }
    }

    char addition[MAX_PATH * 2 + 64];
    _snprintf(addition, sizeof(addition) - 1, "\"plugins\": [\"%s\"]", entry);
    addition[sizeof(addition) - 1] = 0;

    char *close = strrchr(json, '}');
    if (!close) {
        char out[2048];
        _snprintf(out, sizeof(out) - 1, "{\n  \"plugins\": [\"%s\"]\n}\n", entry);
        out[sizeof(out) - 1] = 0;
        FILE *o = _wfopen(configFile, L"wb");
        if (o) { fwrite(out, 1, strlen(out), o); fclose(o); }
        return;
    }
    char *openBrace = strchr(json, '{');
    int empty = openBrace && close == openBrace + 1;
    char out[20000];
    _snprintf(out, sizeof(out) - 1, "%.*s%s%s%s", (int)(close - json), json,
              empty ? "" : ",", "\n  ", addition);
    strncat(out, "\n}\n", sizeof(out) - strlen(out) - 1);
    out[sizeof(out) - 1] = 0;
    FILE *o = _wfopen(configFile, L"wb");
    if (o) { fwrite(out, 1, strlen(out), o); fclose(o); }
}

static void ResolveLocations(void) {
    GetModuleFileNameW(NULL, g_exeDir, MAX_PATH);
    wchar_t *slash = wcsrchr(g_exeDir, L'\\');
    if (slash) *slash = 0;

    /* Pasta de dados do utilizador: %LOCALAPPDATA%\Wallpaper OpenCode.
       O exe permanece exatamente onde a pessoa o descarregou. */
    wchar_t local[MAX_PATH] = L"";
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH) || !local[0]) {
        wchar_t home[MAX_PATH];
        GetEnvironmentVariableW(L"USERPROFILE", home, MAX_PATH);
        JoinPath(local, home, L"AppData\\Local");
    }
    JoinPath(g_pluginDir, local, L"Wallpaper OpenCode");
    CreateDirectoryW(g_pluginDir, NULL);

    /* Alias sem espaços para o OpenCode conseguir carregar o plugin. */
    wchar_t alias[MAX_PATH];
    JoinPath(alias, local, L"WallpaperOpenCode");
    EnsureAlias(alias, g_pluginDir);

    /* Extrai as dependências para a pasta com nome bonito (nunca ao lado do exe). */
    ExtractEmbedded(g_pluginDir);

    /* Registar o plugin em TODOS os locais de configuração possíveis.
       O OpenCode Desktop usa o ambiente do Windows e nem sempre herda XDG_CONFIG_HOME. */
    wchar_t dirs[4][MAX_PATH];
    int dirCount = 0;
    const wchar_t *xdg = _wgetenv(L"XDG_CONFIG_HOME");
    if (xdg && xdg[0]) JoinPath(dirs[dirCount++], xdg, L"opencode");
    {
        wchar_t home[MAX_PATH];
        GetEnvironmentVariableW(L"USERPROFILE", home, MAX_PATH);
        JoinPath(dirs[dirCount++], home, L".config\\opencode");
    }
    {
        wchar_t appdata[MAX_PATH];
        GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH);
        JoinPath(dirs[dirCount++], appdata, L"opencode");
    }
    {
        wchar_t localapp[MAX_PATH];
        GetEnvironmentVariableW(L"LOCALAPPDATA", localapp, MAX_PATH);
        JoinPath(dirs[dirCount++], localapp, L"opencode");
    }
    for (int i = 0; i < dirCount; i++) {
        CreateDirectoryW(dirs[i], NULL);
        wchar_t cfgJson[MAX_PATH];
        JoinPath(cfgJson, dirs[i], L"opencode.json");
        AddPluginEntry(cfgJson, alias);
    }

    g_installedNow = 1;

    JoinPath(g_fitFile, g_pluginDir, L"wallpaper-fit.jpg");
    JoinPath(g_stateFile, g_pluginDir, L"wallpaper.txt");
    JoinPath(g_sourceFile, g_pluginDir, L"wallpaper-source.txt");
    JoinPath(g_bundleFile, g_pluginDir, L"dist\\gui-experimental.cjs");
    JoinPath(g_historyFile, g_pluginDir, L"wallpaper-history.txt");
    JoinPath(g_animFile, g_pluginDir, L"wallpaper-anim.gif");
    JoinPath(g_settingsFile, g_pluginDir, L"settings.txt");
    JoinPath(g_previewFile, g_pluginDir, L"video-preview.jpg");
    JoinPath(g_modeFile, g_pluginDir, L"wallpaper-mode.txt");
    g_animSeq = (int)(GetTickCount() % 100000);
    LoadHistory();
    LoadSettings();
    SaveSettings();

    /* Compatibilidade: se existir uma instalação antiga, escrever também lá. */
    const wchar_t *legacy = L"D:/Programar/opencode-wallpaper";
    wchar_t legacyDir[MAX_PATH];
    wcsncpy(legacyDir, legacy, MAX_PATH - 1);
    legacyDir[MAX_PATH - 1] = 0;
    if (DirExistsW(legacyDir)) {
        JoinPath(g_legacyFitFile, legacyDir, L"wallpaper-fit.jpg");
        JoinPath(g_legacyStateFile, legacyDir, L"wallpaper.txt");
    }
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE prev, LPWSTR cmd, int show) {
    (void)prev; (void)cmd; (void)show;

    SetProcessDPIAware();
    srand((unsigned int)GetTickCount());
    ResolveLocations();
    CheckForUpdates();
    if (g_installedNow) {
        strcpy(g_status, "Dependencias instaladas em: AppData\\Local\\Wallpaper OpenCode. Recarregue o OpenCode uma vez.");
    }
    DetectWindowsTheme();
    HRESULT comStatus = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    GdiplusStartupInput input;
    input.GdiplusVersion = 1;
    input.DebugEventCallback = NULL;
    input.SuppressBackgroundThread = FALSE;
    input.SuppressExternalCodecs = FALSE;
    GdiplusStartup(&g_gdi, &input, NULL);

    wchar_t logoPath[MAX_PATH];
    JoinPath(logoPath, g_pluginDir, L"logo.png");
    if (FileExistsW(logoPath)) GdipLoadImageFromFile(logoPath, &g_logo);

    hFontSmall  = CreateFontW(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    hFontTiny   = CreateFontW(-11, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    hFontBold   = CreateFontW(-15, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    hFontTitle  = CreateFontW(-26, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    hFontNote   = CreateFontW(-13, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    DetectResolution();

    WNDCLASSW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"WallpaperStudioC";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIconW(hInst, MAKEINTRESOURCE(1));
    RegisterClassW(&wc);

    g_hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_COMPOSITED, L"WallpaperStudioC",
        L"OpenCode Wallpaper", WS_POPUP | WS_VISIBLE,
        (GetSystemMetrics(SM_CXSCREEN) - W) / 2, (GetSystemMetrics(SM_CYSCREEN) - H) / 2,
        W, H, NULL, NULL, hInst, NULL);

    if (g_startMin) ShowWindow(g_hwnd, SW_HIDE);

    /* Icone na janela e na barra de tarefas */
    if (wc.hIcon) {
        SendMessageW(g_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)wc.hIcon);
        SendMessageW(g_hwnd, WM_SETICON, ICON_BIG, (LPARAM)wc.hIcon);
    }

    /* Se for aberto com um ficheiro como argumento, carrega e aplica logo. */
    if (cmd && cmd[0]) {
        wchar_t arg[MAX_PATH];
        wcsncpy(arg, cmd, MAX_PATH - 1);
        arg[MAX_PATH - 1] = 0;
        if (arg[0] == L'"') {
            wchar_t *end = wcsrchr(arg, L'"');
            if (end) *end = 0;
            memmove(arg, arg + 1, (wcslen(arg + 1) + 1) * sizeof(wchar_t));
        }
        if (FileExistsW(arg)) LoadImageFile(arg); /* só pré-visualização; aplicar é pelo botão */
    }

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    if (SUCCEEDED(comStatus)) CoUninitialize();
    return 0;
}
