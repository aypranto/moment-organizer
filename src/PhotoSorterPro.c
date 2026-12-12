/* Moment Organizer 1.13  -  by Abu Yousuf Pranto.
   Sorts photos & videos into dated folders by EXIF Date Taken.
   Layout: a classic photo-organizer flow, only with a modern UI:
   Source -> Destination -> Folder Structure -> Duplicate handling
   -> No-EXIF handling -> File Types -> Camera filter -> FIND FILES
   -> file list (With / Without EXIF) -> COPY / MOVE + progress + log.
   Native Win32, single .exe, no install, no internet, no licence.
   v1.13: EVERYTHING LEFT FROM THE REFERENCE APP'S FEATURE LIST.
   Abu said plainly: whatever the reference app has, he needs all of it.
   (1) UNDO LAST COPY/MOVE (free in the reference app): after a
   COPY/MOVE batch finishes, an "UNDO LAST COPY/MOVE" button appears
   (hidden otherwise, hidden again after FIND or after Undo). Undo
   reverses ONLY the last batch, same session, from a move journal
   kept in memory (source path, destination path, file size): after
   COPY it deletes the destination copies (skips a file if missing
   or its size changed); after MOVE it moves files back to the
   original source path when safe (skips if the source already exists
   or the destination is missing). It never restores a file that was
   overwritten in Overwrite mode. (2) MULTI-SELECT CAMERA: the
   single-select Camera dropdown is replaced by a button + checkbox
   popup (Canon, Nikon, Apple, Sony, Fujifilm, Panasonic, All) - pick
   any combination; COPY/MOVE respect the selection. (3) GOOGLE
   TAKEOUT JSON SIDECAR: a photo with no EXIF but a same-name .json
   sidecar is sorted by the photoTakenTime timestamp in the JSON.
   (4) FUJI RAF EXIF: RAF files (FUJIFILM header + embedded JPEG
   EXIF) are now parsed for Date Taken + camera model instead of
   falling back to file date - tested on a synthetic RAF built from a
   real JPEG EXIF segment; real RAF files still need a real-Windows
   test. Nothing else changed: same layout, texts, features.
   v1.12: FULL AUDIT FIXES (after the user's 177-error run, D: -> E:).
   (1) Re-running COPY/MOVE on an already-sorted folder no longer
   renames everything to _1: a file whose destination path is exactly
   its own path is now skipped as "already sorted" instead of being
   renamed. This was the rename the user reported - the second run
   found the sorted files again (subfolders on) and renamed them.
   (2) Camera filter fixed: the filter list had Apple and Sony swapped
   vs the dropdown, so picking Apple filtered Sony and vice versa.
   (3) Video dates fixed: MP4/MOV mvhd creation_time is UTC, but the
   app treated it as local time, so a video shot after midnight local
   landed in the previous day's folder. It is now converted to local
   time. (4) Destination pre-flight: if the destination folder cannot
   be created/accessed, the run now stops with ONE clear message
   instead of one cryptic error per file. (5) ensure_dir_w now handles
   UNC paths (\\server\share\...) instead of silently failing.
   (6) CLI: /noexif:userfolder + /noexiffolder:"path", /from:YYYY-MM-DD
   and /to:YYYY-MM-DD (date-range filter) added. (7) OnWorkDone no
   longer closes the handle of the re-scan thread it just started.
   (8) Rename loop: if all 9999 _N names are taken, the file is now
   counted as an error instead of being counted as renamed and then
   failing. Nothing in the UI changed: same layout, texts, features.
   v1.11: MOVE ACROSS DRIVES FIXED (error 17). MoveFileExW without
   MOVEFILE_COPY_ALLOWED fails with ERROR_NOT_SAME_DEVICE (code 17)
   when source and destination are on different drives (e.g. D: ->
   E:); the flag is now always passed, so cross-drive moves work like
   Windows Explorer. Same-drive moves are still an instant rename.
   v1.12 (parity, with the audit fixes): re-checked against the reference
   app's full feature list (free + Pro) and closed the gaps that fit
   without changing the approved UI: 4 more folder structures (Month
   only, Date only, Camera/Year, Camera/Year/Month - 11 presets total),
   a CLI-only custom folder template ({YYYY} {YY} {MM} {DD} {Month}
   {Camera} {Sep}), CLI /camera /template /separator /dupmatch:contents,
   HEIC/AVIF/WebP/CR3 EXIF reading (EXIF item / WebP EXIF chunk - the
   old code only read mvhd, so those fell back to file date), GoPro
   .thm/.lrv companion files (follow the JPG/MP4 checkboxes), and the
   camera filter now actually limits COPY/MOVE (it used to filter only
   the displayed list - and its Apple/Sony entries were swapped).
   Still missing by design: Undo of the last batch (needs a new button
   + a move journal) and multi-select camera models (needs a new
   control) - both need a UI decision; Mac is N/A (Windows .exe, runs
   in a Windows VM like the reference app).
   v1.10: SIMPLIFIED MOVE - direct move only, no delete option.
   The v1.9 safety checkbox is REMOVED entirely (it made MOVE too
   complicated and added a control the approved preview does not have).
   COPY = copy only, the original stays in the source folder. MOVE =
   a direct move only (MoveFileExW, like Windows Explorer: same drive
   = instant rename, cross drive = Windows handles it). That is all
   MOVE does. This app does NOT delete files - there is no delete
   option anywhere. A small note under COPY / MOVE says so: for
   safety, use COPY first, then delete the originals yourself if you
   want. CLI: /safemove is accepted but ignored (MOVE is always
   direct). COPY is unchanged - always copies, keeps originals.
   v1.8: DARK MODE FIXED (no features removed, nothing taken away -
   only the look). On real Windows the dark theme was inconsistent:
   combo boxes (Folder Structure / Duplicates / No-EXIF / Camera) and
   the date-picker fields stayed WHITE, because those controls are
   painted by the Windows visual styles and ignore WM_CTLCOLOR; the
   "Images"/"Videos" group-box titles sat on the border and looked
   clipped. Fix: in dark mode only, the combos, date pickers and group
   boxes are subclassed and their faces are painted by the app itself
   in the dark theme colours (dark bg, light text, dark chevron);
   Light mode is untouched - it still goes through the default themed
   painting. Also, on Win10/11 the themed controls get the
   "DarkMode_Explorer" theme (darkens combo buttons, checkbox glyphs
   and scrollbars; ignored on Vista/7/8/Wine) and the title bar gets
   the immersive dark-mode attribute (Win10 20H1+, loaded dynamically
   so older Windows is unaffected). The month-calendar popup of the
   date picker is drawn by Windows itself and stays light - that is a
   Windows limitation, the field itself is dark.
   v1.7: Windows Vista/7/8/8.1 support. The import table was already
   Vista-era only (IFileOpenDialog is the floor - Vista+; Segoe UI and
   Consolas ship with Vista+; no Win8/10-only API is called anywhere),
   so the changes are: manifest now declares the Vista supportedOS GUID
   and drops the Win10-only PerMonitorV2 DPI element (system-DPI-aware
   only - on Win10/11 multi-monitor setups the window may be slightly
   less crisp when dragged between monitors of different DPI), and the
   API surface is pinned with _WIN32_WINNT/WINVER 0x0600 (Vista).
   64-bit only: the .exe is PE32+ x86-64 and the installer now refuses
   32-bit Windows with a clear message.
   v1.6: scan detects filenames damaged by the system locale (e.g. Wine
   on Linux under a non-UTF-8 locale strips the high bit off non-ASCII
   bytes, so the name arrives with control characters and CopyFileW can
   only fail with ERROR_INVALID_NAME 123) and skips them with a clear
   message instead of a cryptic copy error. Under a UTF-8 locale - and
   on real Windows, where names always arrive intact - Unicode names
   like a file with Cyrillic and Chinese characters in its name copy
   with their exact name. The file
   pipeline itself was already wide (W) APIs end to end; nothing about
   it needed changing.
   v1.5: About dialog shows the liability disclaimer; v1.4: design/responsive
   rework to match the approved preview (tokens,
   spacing, cards, responsive reflow, 56px COPY/MOVE, flat borders,
   40px list rows, installer icon); v1.3: Unicode (W) file handling end
   to end, modern IFileDialog folder
   picker, sortable virtual list view, double-click to open, CSV export,
   full image/video file-type groups, user-defined No-EXIF folder,
   headless CLI / batch mode, resizable + maximisable window with reflow,
   background worker threads (scan / copy / move never block the UI),
   progress with %, counts, elapsed + ETA, Cancel button, virtual list
   (growable array, metadata only, no thumbnails).
   32-bit Windows support (added after v1.13, same version/features):
   the same source also builds as a 32-bit (PE32, i686) exe for
   32-bit Vista/7/8/8.1/10/11 - no code changes were needed (no
   pointer-size assumptions; Interlocked/long formats are 32-bit safe;
   the folder picker COM and HKCU registry settings work the same,
   with the 32-bit build's settings under the WOW6432Node view when
   run on 64-bit Windows). Each build embeds an architecture-specific
   manifest (processorArchitecture amd64 / x86). The NSIS installer
   is now combined: one Setup detects 32/64-bit Windows and installs
   the matching exe (Program Files / Program Files (x86) accordingly).
   Build (Linux cross-compile, 64-bit):
     x86_64-w64-mingw32-windres -DMO_MANIFEST='"MomentOrganizer-amd64.manifest"' MomentOrganizer.rc -O coff -o MomentOrganizer.res
     x86_64-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer.exe src/PhotoSorterPro.c MomentOrganizer.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
     x86_64-w64-mingw32-strip MomentOrganizer.exe
   Build (Linux cross-compile, 32-bit):
     i686-w64-mingw32-windres -DMO_MANIFEST='"MomentOrganizer-x86.manifest"' MomentOrganizer.rc -O coff -o MomentOrganizer-32.res
     i686-w64-mingw32-gcc -O2 -mwindows -o MomentOrganizer-32bit.exe src/PhotoSorterPro.c MomentOrganizer-32.res -lcomctl32 -lcomdlg32 -lshell32 -lole32 -luuid -lshlwapi -luxtheme
     i686-w64-mingw32-strip MomentOrganizer-32bit.exe
   Build (on Windows, MinGW): same commands. */
#define UNICODE
#define _UNICODE
/* Pin the API surface to Windows Vista (0x0600) so no Win7/8/10-only
   API can creep in through the MinGW headers. */
#define _WIN32_WINNT 0x0600
#define WINVER 0x0600
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <uxtheme.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#pragma comment(lib, "comctl32.lib")

#define ID_SRC_EDIT     101
#define ID_SRC_BROWSE   102
#define ID_DST_EDIT     103
#define ID_DST_BROWSE   104
#define ID_DST_OPEN     105
#define ID_SUBFOLDERS   106
#define ID_STRUCT       107
#define ID_PREVIEW      108
#define ID_DUP          109
#define ID_NOEXIF       110
#define ID_CAMERA       117
#define ID_FIND         118
#define ID_LIST         119
#define ID_COUNT        120
#define ID_COPY         121
#define ID_MOVE         122
#define ID_PROGRESS     123
#define ID_LOG          124
#define ID_STATUS       125
#define ID_TAB_ALL      126
#define ID_TAB_WITH     127
#define ID_TAB_WITHOUT  128
#define ID_THEME        129
#define ID_MONTHFMT     130
#define ID_RANGE_CHK    131
#define ID_FROM         132
#define ID_TO           133
#define ID_EXPORT       134
#define ID_ABOUT        135
#define ID_CANCEL       136
#define ID_WORKLABEL    137
#define ID_FOOTER       138
#define ID_LOGO         139
#define ID_TAGLINE      140
#define ID_NOEXIF_EDIT  141
#define ID_NOEXIF_BROWSE 142
#define ID_UNDO         143
#define ID_CAM_CHK_BASE 300
#define ID_FT_ALLFILES  150
#define ID_FT_IMG_ALL   151
#define ID_FT_IMG_NONE  152
#define ID_FT_VID_ALL   153
#define ID_FT_VID_NONE  154
#define ID_FT_IMG_BASE  200
#define ID_FT_VID_BASE  240
#define ID_TIMER_PROG   1
#define WM_APP_WORKDONE (WM_APP+2)

#define APP_NAME        L"Moment Organizer"
#define APP_VERSION     L"1.13"
#define APP_AUTHOR      L"Abu Yousuf Pranto"
#define REG_KEY         L"Software\\Moment Organizer"

static HINSTANCE g_hInst;
static HWND g_hwnd, g_hSrc, g_hDst, g_hStruct, g_hDup, g_hNoExif, g_hCamera;
static HWND g_hList, g_hProgress, g_hLog, g_hCount, g_hStatus, g_hPreview;
static HWND g_hFind, g_hCopy, g_hMove, g_hCancel, g_hWorkLabel, g_hExport, g_hSafetyNote, g_hUndo;
static HWND g_hTheme, g_hTitle, g_hMonthFmt, g_hFrom, g_hTo, g_hStatusPath;
static HWND g_hNoExifEdit, g_hNoExifBrowse, g_hLogo, g_hFooter, g_hTagline;
static HFONT g_font, g_fontBold, g_fontTitle, g_fontMono, g_fontSmall, g_fontSmallBold;
static HBRUSH g_bgBrush, g_panelBrush, g_cardBrush;
static RECT g_cards[8]; static int g_nCards=0;
static int g_filter = 0; /* 0 all, 1 with, 2 without */
static HICON g_hIconBig = NULL, g_hIconSmall = NULL;

/* ---------- CLI / headless mode ---------- */
static int g_cli = 0;                 /* 1 = running from command line, no GUI */
static HANDLE g_hCliLog = INVALID_HANDLE_VALUE;

/* ---------- themes: exact tokens from the approved preview ---------- */
typedef struct { COLORREF win, card, ink, muted, line, line2, editBg, editInk,
    headerBg, headerInk, listBg, listAlt, listInk, smallBg, smallBorder, smallInk,
    progBg, accent, accentInk, amber, amberBg, good; } Theme;
static int g_dark = 0;            /* 0 = Light (default, like the preview), 1 = Dark */
static Theme g_th;
static int g_monthName = 1;       /* 0 = Month as Number (01), 1 = Month as Name (January); default 1 */
static int g_rangeOn = 0;
static SYSTEMTIME g_from, g_to;
static Theme CurTheme(void){
    Theme t;
    if(!g_dark){
        t.win=RGB(249,249,249); t.card=RGB(255,255,255); t.ink=RGB(27,27,27); t.muted=RGB(93,93,93);
        t.line=RGB(225,225,225); t.line2=RGB(208,208,208); t.editBg=RGB(255,255,255); t.editInk=RGB(27,27,27);
        t.headerBg=RGB(240,240,240); t.headerInk=RGB(51,51,51); t.listBg=RGB(255,255,255); t.listAlt=RGB(248,248,248);
        t.listInk=RGB(27,27,27); t.smallBg=RGB(255,255,255); t.smallBorder=RGB(208,208,208); t.smallInk=RGB(27,27,27);
        t.progBg=RGB(225,225,225); t.accent=RGB(0,103,192); t.accentInk=RGB(255,255,255);
        t.amber=RGB(180,83,9); t.amberBg=RGB(253,243,227); t.good=RGB(16,124,65);
    } else {
        t.win=RGB(32,32,32); t.card=RGB(44,44,44); t.ink=RGB(243,243,243); t.muted=RGB(168,168,168);
        t.line=RGB(58,58,58); t.line2=RGB(74,74,74); t.editBg=RGB(44,44,44); t.editInk=RGB(243,243,243);
        t.headerBg=RGB(42,42,42); t.headerInk=RGB(243,243,243); t.listBg=RGB(44,44,44); t.listAlt=RGB(38,38,38);
        t.listInk=RGB(243,243,243); t.smallBg=RGB(44,44,44); t.smallBorder=RGB(74,74,74); t.smallInk=RGB(243,243,243);
        t.progBg=RGB(58,58,58); t.accent=RGB(76,194,255); t.accentInk=RGB(11,42,61);
        t.amber=RGB(245,176,76); t.amberBg=RGB(58,44,20); t.good=RGB(108,203,95);
    }
    return t;
}
static void LoadTheme(void){
    HKEY k; DWORD v=0, sz=sizeof(v);
    if(RegOpenKeyExW(HKEY_CURRENT_USER,REG_KEY,0,KEY_READ,&k)==ERROR_SUCCESS){
        RegQueryValueExW(k,L"Theme",NULL,NULL,(LPBYTE)&v,&sz); RegCloseKey(k);
    }
    g_dark=(v!=0);
}
static void SaveTheme(void){
    HKEY k;
    if(RegCreateKeyExW(HKEY_CURRENT_USER,REG_KEY,0,NULL,0,KEY_WRITE,NULL,&k,NULL)==ERROR_SUCCESS){
        DWORD v=g_dark?1:0; RegSetValueExW(k,L"Theme",0,REG_DWORD,(LPBYTE)&v,sizeof(v)); RegCloseKey(k);
    }
}
static BOOL CALLBACK InvalidateChild(HWND h,LPARAM l){ (void)l; InvalidateRect(h,NULL,TRUE); UpdateWindow(h); return TRUE; }
static void ApplyDarkControlThemes(void);
static void ApplyTheme(void){
    g_th=CurTheme();
    if(g_bgBrush) DeleteObject(g_bgBrush);
    if(g_panelBrush) DeleteObject(g_panelBrush);
    if(g_cardBrush) DeleteObject(g_cardBrush);
    g_bgBrush=CreateSolidBrush(g_th.win);
    g_panelBrush=CreateSolidBrush(g_th.editBg);
    g_cardBrush=CreateSolidBrush(g_th.card);
    if(g_hwnd) SetClassLongPtrW(g_hwnd,GCLP_HBRBACKGROUND,(LONG_PTR)g_bgBrush);
    if(g_hTheme) SetWindowTextW(g_hTheme,g_dark?L"Light mode":L"Dark mode");
    if(g_hList){ ListView_SetBkColor(g_hList,g_th.listBg); ListView_SetTextBkColor(g_hList,g_th.listBg); ListView_SetTextColor(g_hList,g_th.listInk); }
    if(g_hProgress){ SendMessageW(g_hProgress,PBM_SETBARCOLOR,0,g_th.accent); SendMessageW(g_hProgress,PBM_SETBKCOLOR,0,g_th.progBg); }
    if(g_hwnd){ InvalidateRect(g_hwnd,NULL,TRUE); UpdateWindow(g_hwnd); EnumChildWindows(g_hwnd,InvalidateChild,0); }
    ApplyDarkControlThemes();
}
static HBRUSH BrushForControl(HWND h){
    RECT rc; GetWindowRect(h,&rc); MapWindowPoints(NULL,g_hwnd,(POINT*)&rc,2);
    POINT c={ (rc.left+rc.right)/2, (rc.top+rc.bottom)/2 };
    for(int i=0;i<g_nCards;i++) if(PtInRect(&g_cards[i],c)) return g_cardBrush?g_cardBrush:g_bgBrush;
    return g_bgBrush;
}
static void month_str(int m,wchar_t*out,int outsz){
    static const wchar_t *names[]={L"",L"January",L"February",L"March",L"April",L"May",L"June",L"July",L"August",L"September",L"October",L"November",L"December"};
    if(g_monthName && m>=1 && m<=12) swprintf(out,outsz,L"%ls",names[m]);
    else swprintf(out,outsz,L"%02d",m);
}

/* ---------- options (single source of truth; GUI and CLI both fill this) ---------- */
typedef struct {
    wchar_t src[1024], dst[1024], noexifFolder[1024];
    int structure;      /* 0..6 */
    int dup;            /* 0 Rename, 1 Skip, 2 Overwrite, 3 Duplicates folder */
    int noexif;         /* 0 _NoDate, 1 file date, 2 skip, 3 user-defined folder */
    int subfolders;
    int monthName;
    int rangeOn;
    SYSTEMTIME from, to;
    int camMask;        /* v1.13: bitmask of camera makes, bits 0..5 =
                           Canon, Nikon, Apple, Sony, Fujifilm, Panasonic;
                           0x3F = all. Replaces the old single-select camSel. */
    wchar_t customTemplate[256]; /* structure 11: CLI-only custom folder template */
    int dupMatchContents; /* /dupmatch:contents - a same-named destination file counts as a duplicate only if its contents match */
    int sepMode;        /* {Sep} in custom templates: 0 = '_' (default), 1 = '-', 2 = none */
    /* No safeMove field: v1.11 MOVE is always a direct move. There is
       no copy-then-delete option and no delete option at all. */
} Options;
static Options g_opt;

/* ---------- file types ---------- */
static const wchar_t *IMG_EXTS[] = {L"jpg",L"jpeg",L"png",L"heic",L"heif",L"tiff",L"tif",L"bmp",L"gif",L"webp",L"avif",L"cr2",L"cr3",L"nef",L"arw",L"dng",L"orf",L"rw2",L"raf",L"pef",L"srw",L"x3f",L"psd"};
static const wchar_t *IMG_LABELS[] = {L"JPG",L"JPEG",L"PNG",L"HEIC",L"HEIF",L"TIFF",L"TIF",L"BMP",L"GIF",L"WEBP",L"AVIF",L"CR2",L"CR3",L"NEF",L"ARW",L"DNG",L"ORF",L"RW2",L"RAF",L"PEF",L"SRW",L"X3F",L"PSD"};
#define N_IMG 23
static const wchar_t *VID_EXTS[] = {L"mp4",L"mov",L"avi",L"mkv",L"wmv",L"flv",L"webm",L"m4v",L"3gp",L"3g2",L"mts",L"m2ts",L"mp4v",L"mpg",L"mpeg",L"asf"};
static const wchar_t *VID_LABELS[] = {L"MP4",L"MOV",L"AVI",L"MKV",L"WMV",L"FLV",L"WEBM",L"M4V",L"3GP",L"3G2",L"MTS",L"M2TS",L"MP4V",L"MPG",L"MPEG",L"ASF"};
#define N_VID 16
static int g_ftImg[N_IMG], g_ftVid[N_VID], g_ftAllFiles = 0;
static HWND g_hFtImg[N_IMG], g_hFtVid[N_VID], g_hFtAllFiles;
/* Dark-mode extras for themed controls (v1.8). On Win10 1809+ the
   "DarkMode_Explorer" theme darkens the parts the app does not paint
   itself: combo dropdown buttons/frames, date-picker buttons,
   checkbox glyphs, list-view and window scrollbars. On Vista/7/8 and
   under Wine the theme name is unknown and SetWindowTheme simply does
   nothing - safe. Light mode restores the default theme (NULL).
   The title bar is darkened with DWMWA_USE_IMMERSIVE_DARK_MODE (20,
   Win10 20H1+), loaded dynamically so older Windows is unaffected. */
static void ThemeOne(HWND h){
    if(!h) return;
    SetWindowTheme(h, g_dark?L"DarkMode_Explorer":NULL, NULL);
}
static void ApplyDarkControlThemes(void){
    HWND combos[3]={g_hStruct,g_hDup,g_hNoExif};
    for(int i=0;i<3;i++) ThemeOne(combos[i]);
    ThemeOne(g_hFrom); ThemeOne(g_hTo);
    for(int i=0;i<N_IMG;i++) ThemeOne(g_hFtImg[i]);
    for(int i=0;i<N_VID;i++) ThemeOne(g_hFtVid[i]);
    ThemeOne(g_hFtAllFiles);
    if(g_hwnd){
        ThemeOne(GetDlgItem(g_hwnd,ID_SUBFOLDERS));
        ThemeOne(GetDlgItem(g_hwnd,ID_MONTHFMT));
        ThemeOne(GetDlgItem(g_hwnd,ID_RANGE_CHK));
    }
    /* List view: in dark mode use the dark Explorer theme (dark
       scrollbar); in light mode keep the old no-theme setting, which
       is what the custom header painting was built against. */
    if(g_hList) SetWindowTheme(g_hList, g_dark?L"DarkMode_Explorer":L"", L"");
    /* Main window scrollbar. */
    if(g_hwnd) SetWindowTheme(g_hwnd, g_dark?L"DarkMode_Explorer":NULL, NULL);
    /* Title bar (Win10 20H1+ only; harmless elsewhere). */
    if(g_hwnd){
        HMODULE dwm=LoadLibraryW(L"dwmapi.dll");
        if(dwm){
            typedef HRESULT (WINAPI *DwmSetWindowAttributeFn)(HWND,DWORD,LPCVOID,DWORD);
            DwmSetWindowAttributeFn f=(DwmSetWindowAttributeFn)GetProcAddress(dwm,"DwmSetWindowAttribute");
            if(f){ BOOL v=g_dark?TRUE:FALSE; f(g_hwnd,20,&v,sizeof(v)); }
            FreeLibrary(dwm);
        }
    }
}

/* ---------- file list (metadata only; no thumbnails, no file contents) ---------- */
typedef struct {
    wchar_t path[512];
    wchar_t name[260];
    wchar_t dateStr[64];      /* YYYY:MM:DD HH:MM:SS or file date */
    int year, month, day;
    int hasExif;
    wchar_t camera[64];
    int id;
} FileItem;
static FileItem *g_items = NULL;
static int g_count = 0, g_cap = 0, g_nextId = 1;
static int g_withCount = 0, g_withoutCount = 0;
/* Files whose names arrived damaged (contain control characters, which a
   real Windows filename can never have) - skipped at scan time, see scan_dir. */
static int g_damagedSkipped = 0;
/* virtual-list view: displayed row -> index into g_items */
static int *g_viewIdx = NULL;
static int g_viewCount = 0, g_viewCap = 0;
static int g_sortCol = 0, g_sortDir = 1;

/* ---------- worker thread state ---------- */
static HANDLE g_hThread = NULL;
static volatile LONG g_working = 0;   /* 0 idle, 1 scanning, 2 processing */
static volatile LONG g_cancel = 0;
static volatile LONG g_cancelled = 0;
static int g_procIsMove = 0;
static DWORD g_workStart = 0;
static volatile LONG g_progDone = 0, g_progTotal = 0;
static CRITICAL_SECTION g_csProg, g_csLog;
static wchar_t g_curFile[300];
static wchar_t g_logBuf[65536];
static int g_logLen = 0;
static int g_ok = 0, g_skipped = 0, g_renamed = 0, g_errors = 0;

/* ---------- v1.13: Undo Last Copy/Move ----------
   Move journal, kept in memory only, for the LAST batch only (same
   session, like the reference app). Each entry records where the file
   came from, where it went, and how big it was - the size check is
   what stops Undo from touching a file that was edited or replaced
   after the batch. The journal is cleared when a new COPY/MOVE starts
   and consumed (cleared) by Undo itself. */
typedef struct { wchar_t src[512]; wchar_t dst[1200]; unsigned long long size; } UndoEntry;
static UndoEntry *g_undo = NULL;
static int g_undoCount = 0, g_undoCap = 0, g_undoIsMove = 0, g_undoAvailable = 0;
static int g_keepUndo = 0;   /* set around the automatic re-scan after a MOVE so it does not hide Undo */
static int g_undoDone = 0, g_undoSkipped = 0;

/* ---------- v1.13: multi-select camera ----------
   Bitmask of selected makes (bits 0..5 = Canon, Nikon, Apple, Sony,
   Fujifilm, Panasonic; 0x3F = all). The GUI control is a button in the
   same spot as the old dropdown; clicking it opens a small checkbox
   popup. g_hCamPopup is the popup window, g_hCamChk its checkboxes
   (index 0 = "All camera models", 1..6 = the makes). */
static int g_camMask = 0x3F;
static HWND g_hCamPopup = NULL;
static HWND g_hCamChk[7] = {0};
static const wchar_t *CAM_MAKES[] = {L"Canon",L"Nikon",L"Apple",L"Sony",L"Fujifilm",L"Panasonic"};
#define N_CAM 6

/* ---------- string helpers ---------- */
static int w2u(const wchar_t *w, char *out, int outsz){
    return WideCharToMultiByte(CP_UTF8,0,w,-1,out,outsz,NULL,NULL);
}
static void lower_w(wchar_t *s){ for(wchar_t*p=s;*p;p++) *p=towlower(*p); }
static void fmt_time(DWORD ms, wchar_t *out, int outsz){
    DWORD s = ms/1000;
    swprintf(out,outsz,L"%02lu:%02lu", s/60, s%60);
}
static void fmt_num(long n, wchar_t *out, int outsz){
    wchar_t tmp[32]; swprintf(tmp,32,L"%ld",n);
    int len=wcslen(tmp), o=0, first = len%3; if(first==0) first=3;
    for(int i=0;i<len;i++){
        if(i>0 && (i-first)%3==0) { if(o<outsz-2) out[o++]=L','; }
        if(o<outsz-1) out[o++]=tmp[i];
    }
    out[o]=0;
}

/* ---------- logging: worker threads append to a buffer, UI drains it ---------- */
static void CliPrint(const wchar_t *s);
static void LogMsg(const wchar_t *fmt, ...) {
    wchar_t buf[2048]; va_list ap; va_start(ap, fmt);
    _vsnwprintf(buf, 2047, fmt, ap); va_end(ap);
    buf[2047]=0;
    if(g_cli){
        wchar_t line[2100];
        swprintf(line,2099,L"%ls\r\n",buf);
        CliPrint(line);
        if(g_hCliLog!=INVALID_HANDLE_VALUE){
            char u8[4200]; int n=w2u(line,u8,sizeof(u8)); if(n>0){ DWORD ww=0; WriteFile(g_hCliLog,u8,(DWORD)n-1,&ww,NULL); }
        }
        return;
    }
    EnterCriticalSection(&g_csLog);
    int len=(int)wcslen(buf);
    if(g_logLen+len+2 < 65000){
        wcscpy(g_logBuf+g_logLen, buf); g_logLen+=len;
        wcscpy(g_logBuf+g_logLen, L"\r\n"); g_logLen+=2;
    }
    LeaveCriticalSection(&g_csLog);
}
static void DrainLog(void){
    if(!g_hLog || g_logLen==0) return;
    wchar_t tmp[65536];
    EnterCriticalSection(&g_csLog);
    wcscpy(tmp,g_logBuf); g_logLen=0; g_logBuf[0]=0;
    LeaveCriticalSection(&g_csLog);
    int len = GetWindowTextLengthW(g_hLog);
    SendMessageW(g_hLog, EM_SETSEL, (WPARAM)len, (LPARAM)len);
    SendMessageW(g_hLog, EM_REPLACESEL, 0, (LPARAM)tmp);
    SendMessageW(g_hLog, EM_SCROLLCARET, 0, 0);
}
static void Pump(void){ MSG m; while(PeekMessageW(&m,NULL,0,0,PM_REMOVE)){ TranslateMessage(&m); DispatchMessageW(&m);} }

/* ---------- date helpers ---------- */
static int days_to_ymd(long z, int *y, int *m, int *d){
    z += 719468; long era = (z>=0?z:z-146096)/146097;
    unsigned doe = (unsigned)(z - era*146097);
    unsigned yoe = (doe - doe/1460 + doe/36524 - doe/146096)/365;
    long yy = (long)yoe + era*400;
    unsigned doy = doe - (365*yoe + yoe/4 - yoe/100);
    unsigned mp = (5*doy + 2)/153;
    *d = doy - (153*mp+2)/5 + 1;
    *m = mp < 10 ? mp+3 : mp-9;
    *y = (int)(yy + (*m<=2));
    return 1;
}
static int parse_exif_date(const char *s, int *y,int *m,int *d){
    if(!s || strlen(s)<10) return 0;
    if(!(isdigit((unsigned char)s[0])&&isdigit((unsigned char)s[1])&&isdigit((unsigned char)s[2])&&isdigit((unsigned char)s[3]))) return 0;
    *y=atoi(s); *m=atoi(s+5); *d=atoi(s+8);
    return (*y>=1990 && *y<=2100 && *m>=1 && *m<=12 && *d>=1 && *d<=31);
}
static void sanitize_w(wchar_t *s){
    for(wchar_t *p=s;*p;p++){ if(*p==L'\\'||*p==L'/'||*p==L':'||*p==L'*'||*p==L'?'||*p==L'"'||*p==L'<'||*p==L'>'||*p==L'|') *p=L' '; }
    while(wcslen(s)>0 && s[wcslen(s)-1]==L' ') s[wcslen(s)-1]=0;
    while(*s==L' ') memmove(s,s+1,(wcslen(s))*sizeof(wchar_t));
    if(!*s) wcscpy(s,L"Unknown");
}

/* ---------- TIFF / EXIF parsing (byte buffer; header only, never whole file) ---------- */
static unsigned short rd16(const unsigned char*b,int le){ return le?(unsigned short)(b[0]|(b[1]<<8)):(unsigned short)((b[0]<<8)|b[1]); }
static unsigned int rd32(const unsigned char*b,int le){ return le?(unsigned int)(b[0]|(b[1]<<8)|((unsigned int)b[2]<<16)|((unsigned int)b[3]<<24)):(unsigned int)(((unsigned int)b[0]<<24)|((unsigned int)b[1]<<16)|(b[2]<<8)|b[3]); }
static int get_ascii(const unsigned char*buf,size_t len,size_t off,unsigned int cnt,char*out,int outsz){
    if(off+cnt>len||cnt==0) return 0;
    size_t n=cnt< (unsigned)(outsz-1)?cnt:(unsigned)(outsz-1);
    memcpy(out,buf+off,n); out[n]=0;
    while(n>0 && (out[n-1]==0||out[n-1]==' ')) out[--n]=0;
    return 1;
}
/* Parse TIFF starting at tiffOff. Returns 1 if a date was found. */
static int parse_tiff(const unsigned char*buf,size_t len,size_t tiffOff,char*dateOut,char*camOut){
    if(tiffOff+8>len) return 0;
    int le = (buf[tiffOff]=='I');
    if(!( (le&&buf[tiffOff+1]=='I') || (!le&&buf[tiffOff]=='M'&&buf[tiffOff+1]=='M') )) return 0;
    if(rd16(buf+tiffOff+2,le)!=42) return 0;
    unsigned int ifdOff = rd32(buf+tiffOff+4,le);
    unsigned int exifPtr=0; int found=0;
    char make[64]="", model[64]="";
    for(int pass=0;pass<2 && !found;pass++){
        size_t base = tiffOff + (pass==0?ifdOff:exifPtr);
        if(base+2>len) break;
        int n = rd16(buf+base,le);
        for(int i=0;i<n;i++){
            size_t e = base+2+(size_t)i*12; if(e+12>len) break;
            unsigned short tag=rd16(buf+e,le), type=rd16(buf+e+2,le);
            unsigned int cnt=rd32(buf+e+4,le), val=rd32(buf+e+8,le);
            size_t dataOff = (type==2 && cnt<=4) ? e+8 : (size_t)tiffOff+val;
            if(type==2 && cnt>4) dataOff=(size_t)tiffOff+val;
            if(tag==0x8769 && pass==0){ exifPtr=val; }
            else if(tag==0x010F){ get_ascii(buf,len,dataOff,cnt,make,sizeof(make)); }
            else if(tag==0x0110){ get_ascii(buf,len,dataOff,cnt,model,sizeof(model)); }
            else if(tag==0x9003||tag==0x9004||tag==0x0132){ /* DateTimeOriginal, DateTimeDigitized, DateTime */
                char tmp[32]; if(get_ascii(buf,len,dataOff,cnt,tmp,sizeof(tmp))){
                    int y,m,d; if(parse_exif_date(tmp,&y,&m,&d)){ strcpy(dateOut,tmp); found=1; }
                }
            }
        }
        if(pass==0 && !exifPtr) break;
    }
    if(camOut){
        if(model[0]){
            /* avoid "Canon Canon EOS R6": the model often already contains the make */
            if(make[0] && _strnicmp(model,make,strlen(make))==0) snprintf(camOut,80,"%s",model);
            else snprintf(camOut,80,"%s %s",make,model);
        }
        else if(make[0]) snprintf(camOut,80,"%s",make);
        else strcpy(camOut,"Unknown");
    }
    return found;
}
/* Read only the header of a file (EXIF/mvhd live at the start). Never the whole file. */
static int read_file_head(const wchar_t*path,unsigned char**out,size_t maxBytes){
    HANDLE h=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE) return 0;
    DWORD sz=GetFileSize(h,NULL);
    if(sz==INVALID_FILE_SIZE||sz==0){ CloseHandle(h); return 0; }
    if(sz>(DWORD)maxBytes) sz=(DWORD)maxBytes;
    unsigned char*b=(unsigned char*)malloc(sz+16); if(!b){ CloseHandle(h); return 0; }
    DWORD n=0; ReadFile(h,b,sz,&n,NULL); CloseHandle(h); *out=b; return (int)n;
}
static int is_video_ext(const wchar_t *path){
    const wchar_t *dot=wcsrchr(path,L'.'); if(!dot) return 0;
    wchar_t e[16]; int i; for(i=0;dot[i+1]&&i<14;i++) e[i]=towlower(dot[i+1]); e[i]=0;
    if(!wcscmp(e,L"lrv")) return 1; /* GoPro low-res companion: video */
    for(int k=0;k<N_VID;k++) if(!wcscmp(e,VID_EXTS[k])) return 1;
    return 0;
}
/* Returns 1 if EXIF date found. Fills dateOut "YYYY:MM:DD HH:MM:SS", camOut. */
static int get_exif(const wchar_t*path,char*dateOut,char*camOut){
    dateOut[0]=0; strcpy(camOut,"Unknown");
    /* v1.13: RAF files carry their EXIF inside an embedded JPEG preview
       that can sit past the first 512 KB, so read a bigger header for
       them (the file itself is never read whole). */
    int isRaf=0; { const wchar_t *dot=wcsrchr(path,L'.'); if(dot){ wchar_t e[8]; int i; for(i=0;dot[i+1]&&i<6;i++) e[i]=towlower(dot[i+1]); e[i]=0; if(!wcscmp(e,L"raf")) isRaf=1; } }
    size_t maxBytes = isRaf ? (size_t)8*1024*1024 : (is_video_ext(path) ? (size_t)2*1024*1024 : (size_t)512*1024);
    unsigned char*buf=NULL; int n=read_file_head(path,&buf,maxBytes);
    if(!buf||n<16) { if(buf) free(buf); return 0; }
    int found=0;
    if(n>=2 && buf[0]==0xFF && buf[1]==0xD8){ /* JPEG */
        size_t off=2;
        while(off+4<=(size_t)n && !found){
            if(buf[off]!=0xFF){ off++; continue; }
            unsigned char marker=buf[off+1];
            if(marker==0xD9||marker==0xDA) break;
            unsigned int segLen=(buf[off+2]<<8)|buf[off+3];
            if(marker==0xE1 && segLen>=8 && memcmp(buf+off+4,"Exif",4)==0){
                found=parse_tiff(buf,n,off+10,dateOut,camOut);
            }
            if(segLen<2) break; off+=2+segLen;
        }
    } else if(n>=8 && ((buf[0]=='I'&&buf[1]=='I')||(buf[0]=='M'&&buf[1]=='M'))){ /* TIFF / RAW (CR2/NEF/DNG) */
        found=parse_tiff(buf,n,0,dateOut,camOut);
    } else if(n>=8 && buf[0]==0x89 && memcmp(buf+1,"PNG",3)==0){ /* PNG: eXIf chunk */
        size_t off=8;
        while(off+12<=(size_t)n){
            unsigned int clen=(buf[off]<<24)|(buf[off+1]<<16)|(buf[off+2]<<8)|buf[off+3];
            if(memcmp(buf+off+4,"eXIf",4)==0){ found=parse_tiff(buf,n,off+8,dateOut,camOut); break; }
            off+=12+clen; if(clen> (unsigned)n) break;
        }
    } else if(n>=12 && memcmp(buf,"RIFF",4)==0 && memcmp(buf+8,"WEBP",4)==0){ /* WebP: EXIF chunk holds a TIFF header */
        size_t off=12;
        while(off+8<=(size_t)n){
            unsigned int clen=buf[off+4]|(buf[off+5]<<8)|(buf[off+6]<<16)|((unsigned)buf[off+7]<<24);
            if(memcmp(buf+off,"EXIF",4)==0){ found=parse_tiff(buf,n,off+8,dateOut,camOut); break; }
            off+=8+clen+(clen&1); if(clen>(unsigned)n) break;
        }
    } else { /* HEIC / AVIF / CR3: the EXIF item data starts with "Exif\0\0"
              followed by a TIFF header (iPhone HEIC, AVIF, Canon CR3).
              The old code only looked for mvhd here, so those files fell
              back to file date. MP4 / MOV: mvhd creation_time. */
        for(int i=0;i+10<n && !found;i++){
            if(memcmp(buf+i,"Exif\0\0",6)==0) found=parse_tiff(buf,n,i+6,dateOut,camOut);
        }
        if(!found) for(int i=0;i+32<n;i++){
            if(memcmp(buf+i,"mvhd",4)==0){
                unsigned char ver=buf[i+4];
                unsigned long long ct64=0;
                if(ver==1){ ct64=((unsigned long long)buf[i+12]<<56)|((unsigned long long)buf[i+13]<<48)|((unsigned long long)buf[i+14]<<40)|((unsigned long long)buf[i+15]<<32)|((unsigned long long)buf[i+16]<<24)|((unsigned long long)buf[i+17]<<16)|((unsigned long long)buf[i+18]<<8)|buf[i+19]; }
                else { ct64=((unsigned)buf[i+8]<<24)|((unsigned)buf[i+9]<<16)|((unsigned)buf[i+10]<<8)|buf[i+11]; }
                /* v1.12 FIX: mvhd creation_time is UTC, but the old code
                   treated it as local time, so a video shot after midnight
                   local time landed in the previous day's folder (e.g.
                   00:30 in Dhaka = 18:30 UTC the day before). Convert to
                   local time via FILETIME like Windows Explorer does. */
                int y=0,m=0,d=0;
                if(ct64>2082844800ULL){
                    unsigned long long unixSec=ct64-2082844800ULL; /* 1904 -> 1970 */
                    ULARGE_INTEGER ft; ft.QuadPart=(unixSec+11644473600ULL)*10000000ULL;
                    FILETIME localFt; SYSTEMTIME st;
                    if(FileTimeToLocalFileTime((FILETIME*)&ft,&localFt)
                       && FileTimeToSystemTime(&localFt,&st)){
                        y=st.wYear; m=st.wMonth; d=st.wDay;
                    }
                }
                if(y==0){ /* fallback: old UTC-day math if conversion failed */
                    long days=(long)(ct64/86400) - 24107; /* 1904-01-01 -> 1970-01-01 = 24107 days */
                    days_to_ymd(days,&y,&m,&d);
                }
                if(y>=1990&&y<=2100){ snprintf(dateOut,32,"%04d:%02d:%02d 00:00:00",y,m,d); found=1; }
                break;
            }
        }
    }
    free(buf); return found;
}
static int get_file_date(const wchar_t*path,int*y,int*m,int*d){
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if(!GetFileAttributesExW(path,GetFileExInfoStandard,&fa)) return 0;
    SYSTEMTIME st; if(!FileTimeToSystemTime(&fa.ftLastWriteTime,&st)) return 0;
    *y=st.wYear; *m=st.wMonth; *d=st.wDay; return 1;
}

/* ---------- v1.13: Google Takeout JSON sidecar ----------
   A photo with no EXIF but a same-name .json sidecar (Google Takeout
   writes "IMG_1234.jpg.json" next to the photo) is sorted by the
   photoTakenTime timestamp in that JSON, like the reference app.
   Only the timestamp is read - the JSON is never shown anywhere.
   Returns 1 and fills y/m/d + dateOut "YYYY:MM:DD HH:MM:SS". */
static int takeout_json_date(const wchar_t*path,int*y,int*m,int*d,char*dateOut){
    const wchar_t *variants[2];
    wchar_t stem[1100];
    wcsncpy(stem,path,1099); stem[1099]=0;
    wchar_t *dot=wcsrchr(stem,L'.'); if(dot) *dot=0;
    wchar_t v0[1100], v1[1100];
    swprintf(v0,1099,L"%ls.json",path);
    swprintf(v1,1099,L"%ls.json",stem);
    variants[0]=v0; variants[1]=v1;
    for(int vi=0; vi<2; vi++){
        unsigned char*buf=NULL; int n=read_file_head(variants[vi],&buf,65536);
        if(!buf||n<16){ if(buf) free(buf); continue; }
        /* Find "photoTakenTime" (14 chars), then the "timestamp" value after it. */
        int found=0;
        for(int i=0;i+14<n && !found;i++){
            if(memcmp(buf+i,"photoTakenTime",14)==0){
                for(int j=i;j+11<n && j<i+400;j++){
                    if(memcmp(buf+j,"timestamp",9)==0){
                        /* timestamp value: digits inside quotes, or bare digits */
                        int k=j+9;
                        while(k<n && !(buf[k]>='0'&&buf[k]<='9')) k++;
                        unsigned long long ts=0; int nd=0;
                        while(k<n && buf[k]>='0'&&buf[k]<='9' && nd<20){ ts=ts*10+(buf[k]-'0'); k++; nd++; }
                        if(nd>=9 && ts>1000000000ULL){
                            ULARGE_INTEGER ft; ft.QuadPart=(ts+11644473600ULL)*10000000ULL;
                            FILETIME localFt; SYSTEMTIME st;
                            if(FileTimeToLocalFileTime((FILETIME*)&ft,&localFt)
                               && FileTimeToSystemTime(&localFt,&st)){
                                *y=st.wYear; *m=st.wMonth; *d=st.wDay;
                                snprintf(dateOut,32,"%04d:%02d:%02d %02d:%02d:%02d",
                                    st.wYear,st.wMonth,st.wDay,st.wHour,st.wMinute,st.wSecond);
                                found=1;
                            }
                        }
                        break;
                    }
                }
            }
        }
        free(buf);
        if(found) return 1;
    }
    return 0;
}

/* ---------- scan ---------- */
static void add_item(const wchar_t*path){
    if(g_cancel) return;
    if(g_count>=g_cap){ g_cap=g_cap?g_cap*2:1024; g_items=(FileItem*)realloc(g_items,g_cap*sizeof(FileItem)); if(!g_items){ g_cap=0; g_count=0; return; } }
    FileItem *it=&g_items[g_count];
    memset(it,0,sizeof(*it));
    wcsncpy(it->path,path,511);
    const wchar_t *slash=wcsrchr(path,L'\\'); wcsncpy(it->name,slash?slash+1:path,259);
    it->id=g_nextId++;
    char dateBuf[32], cam[80];
    it->hasExif=get_exif(path,dateBuf,cam);
    MultiByteToWideChar(CP_UTF8,0,cam,-1,it->camera,64);
    sanitize_w(it->camera);
    if(it->hasExif){ MultiByteToWideChar(CP_UTF8,0,dateBuf,-1,it->dateStr,64); parse_exif_date(dateBuf,&it->year,&it->month,&it->day); }
    else {
        /* v1.13: no EXIF - try the Google Takeout .json sidecar before
           falling back to the file date. A Takeout date counts as a
           real "date taken": the file sorts into its date folder and
           shows up under "With EXIF date". */
        int ty=0,tm=0,td=0; char tbuf[32];
        if(takeout_json_date(path,&ty,&tm,&td,tbuf)){
            it->hasExif=1; it->year=ty; it->month=tm; it->day=td;
            MultiByteToWideChar(CP_UTF8,0,tbuf,-1,it->dateStr,64);
            wcscat(it->dateStr,L" (Takeout)");
            parse_exif_date(tbuf,&it->year,&it->month,&it->day);
        }
        else {
            int y,m,d; if(get_file_date(path,&y,&m,&d)){ it->year=y; it->month=m; it->day=d; swprintf(it->dateStr,64,L"%04d:%02d:%02d (file date)",y,m,d); }
            else { it->year=0; it->month=0; it->day=0; wcscpy(it->dateStr,L"No date"); }
        }
    }
    if(g_opt.rangeOn){
        int ord=it->year*372+it->month*31+it->day;
        int fo=g_opt.from.wYear*372+g_opt.from.wMonth*31+g_opt.from.wDay;
        int to=g_opt.to.wYear*372+g_opt.to.wMonth*31+g_opt.to.wDay;
        if(it->year==0 || ord<fo || ord>to) return;
    }
    /* camera filter is applied at view time (RebuildView), so changing the
       dropdown after a scan re-filters instantly without re-scanning. */
    g_count++;
    if(it->hasExif) g_withCount++; else g_withoutCount++;
    InterlockedExchange(&g_progDone, g_count);
    EnterCriticalSection(&g_csProg);
    wcsncpy(g_curFile, it->name, 299);
    LeaveCriticalSection(&g_csProg);
}
static int ext_enabled(const wchar_t*path){
    if(g_ftAllFiles) return 1;
    const wchar_t *dot=wcsrchr(path,L'.'); if(!dot) return 0;
    wchar_t e[16]; int i; for(i=0;dot[i+1]&&i<14;i++) e[i]=towlower(dot[i+1]); e[i]=0;
    /* GoPro companion files: .thm is a JPEG thumbnail, .lrv is a low-res
       MP4 - they follow the JPG / MP4 checkboxes, no extra UI needed. */
    if(!wcscmp(e,L"thm")) return g_ftImg[0];
    if(!wcscmp(e,L"lrv")) return g_ftVid[0];
    for(int k=0;k<N_IMG;k++) if(!wcscmp(e,IMG_EXTS[k])) return g_ftImg[k];
    for(int k=0;k<N_VID;k++) if(!wcscmp(e,VID_EXTS[k])) return g_ftVid[k];
    return 0;
}
static void scan_dir(const wchar_t*dir,int recursive){
    if(g_cancel) return;
    wchar_t pattern[1100]; swprintf(pattern,1099,L"%ls\\*",dir);
    WIN32_FIND_DATAW fd; HANDLE h=FindFirstFileW(pattern,&fd);
    if(h==INVALID_HANDLE_VALUE) return;
    do{
        if(g_cancel) break;
        if(!wcscmp(fd.cFileName,L".")||!wcscmp(fd.cFileName,L"..")) continue;
        /* A real Windows filename can never contain control characters
           (U+0000-U+001F). If one shows up here, the name was damaged by
           the environment before the app ever saw it - e.g. Wine on Linux
           running under a non-UTF-8 locale (LC_CTYPE=POSIX) strips the
           high bit off every non-ASCII byte, so a Cyrillic/Chinese
           filename arrives with control characters in it. The
           true name is already lost at that point, so CopyFileW could
           only fail with ERROR_INVALID_NAME (123). Skip the file with a
           clear message instead of a cryptic copy error. On real Windows
           this never triggers: FindFirstFileW always returns the true
           UTF-16 name and the file copies normally. */
        int damaged=0; for(wchar_t *q=fd.cFileName;*q;q++) if(*q<0x20){ damaged=1; break; }
        if(damaged){
            g_damagedSkipped++;
            wchar_t disp[260]; int di=0;
            for(wchar_t *q=fd.cFileName;*q&&di<259;q++) disp[di++]=(*q<0x20)?L'?':*q;
            disp[di]=0;
            LogMsg(L"SKIP: \"%ls\" - filename contains invalid characters; the name was damaged by the system locale before the app saw it (on Linux/Wine, run with LC_ALL=C.UTF-8).", disp);
            continue;
        }
        wchar_t full[1100]; swprintf(full,1099,L"%ls\\%ls",dir,fd.cFileName);
        if(fd.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY){ if(recursive) scan_dir(full,recursive); }
        else if(ext_enabled(full)){ add_item(full); }
    }while(FindNextFileW(h,&fd));
    FindClose(h);
}
static void ScanCore(void){
    g_count=0; g_withCount=0; g_withoutCount=0; g_nextId=1; g_damagedSkipped=0;
    InterlockedExchange(&g_progDone,0);
    scan_dir(g_opt.src, g_opt.subfolders);
}

/* ---------- destination path ---------- */
static const wchar_t *STRUCT_NAMES[] = {
    L"Year/Month/Date", L"Year/Month", L"Year/Month/Date/Camera", L"Year",
    L"Year-Month-Date", L"Year/Month/Camera", L"Camera/Year/Month/Date",
    L"Month only", L"Date only", L"Camera/Year", L"Camera/Year/Month",
    L"Custom template"};
#define N_STRUCT 12
/* Custom folder template (structure 11, CLI-only): expand tokens
   {YYYY} {YY} {MM} {DD} {Month} {Camera} {Sep} into a relative folder
   path, one segment per '/' in the template. Empty segments are
   skipped; segments are sanitised like camera names. {Sep} is '_',
   '-' or nothing, from /separator (default '_'). {Month} follows the
   "Use month as name" setting, like the presets. */
static void expand_template(FileItem*it,wchar_t*rel,int relsz){
    wchar_t cam[64]; wcsncpy(cam,it->camera,63); cam[63]=0; sanitize_w(cam);
    wchar_t mon[16]; month_str(it->month,mon,16);
    wchar_t sep[2]={0,0};
    if(g_opt.sepMode==0) sep[0]=L'_'; else if(g_opt.sepMode==1) sep[0]=L'-';
    wchar_t flat[1100]; int o=0; flat[0]=0;
    const wchar_t *p=g_opt.customTemplate;
    while(*p && o<1090){
        if(*p==L'{' ){
            const wchar_t *e=wcschr(p,L'}');
            if(e){
                wchar_t tok[16]; size_t tl=e-p-1; if(tl>15) tl=15;
                wcsncpy(tok,p+1,tl); tok[tl]=0;
                wchar_t rep[64]=L"";
                if(!wcscmp(tok,L"YYYY")) swprintf(rep,64,L"%04d",it->year);
                else if(!wcscmp(tok,L"YY")) swprintf(rep,64,L"%02d",it->year%100);
                else if(!wcscmp(tok,L"MM")) swprintf(rep,64,L"%02d",it->month);
                else if(!wcscmp(tok,L"DD")) swprintf(rep,64,L"%02d",it->day);
                else if(!wcscmp(tok,L"Month")) wcsncpy(rep,mon,63);
                else if(!wcscmp(tok,L"Camera")) wcsncpy(rep,cam,63);
                else if(!wcscmp(tok,L"Sep")) wcsncpy(rep,sep,63);
                /* unknown tokens expand to nothing */
                int rl=wcslen(rep);
                if(o+rl<1090){ wcscpy(flat+o,rep); o+=rl; }
                p=e+1; continue;
            }
        }
        flat[o++]=*p++; flat[o]=0;
    }
    /* Split on '/', sanitise each segment, skip empties, join with '\'. */
    rel[0]=0; int rl=0;
    wchar_t *seg=flat;
    for(wchar_t *q=flat;;q++){
        if(*q==L'/'||*q==0){
            wchar_t save=*q; *q=0;
            sanitize_w(seg);
            if(seg[0]){
                if(rl>0 && rl<relsz-1) rel[rl++]=L'\\';
                int sl=wcslen(seg);
                if(rl+sl<relsz-1){ wcscpy(rel+rl,seg); rl+=sl; }
            }
            if(!save) break;
            seg=q+1;
        }
    }
    rel[rl]=0;
    if(rl+1+(int)wcslen(it->name)<relsz-1){
        if(rl>0) rel[rl++]=L'\\';
        wcscpy(rel+rl,it->name);
    }
}
/* Computes rel (relative folder+name under destination) and abs (full path).
   Returns 0 when the file must be skipped (empty abs). */
static int build_dest(FileItem*it,wchar_t*rel,int relsz,wchar_t*abs,int absz){
    int st=g_opt.structure; if(st<0||st>11) st=0;
    wchar_t cam[64]; wcsncpy(cam,it->camera,63); cam[63]=0; sanitize_w(cam);
    wchar_t mon[16]; month_str(it->month,mon,16);
    rel[0]=0; abs[0]=0;
    if(!it->hasExif){
        if(g_opt.noexif==2) return 0; /* skip */
        if(g_opt.noexif==0){ swprintf(rel,relsz,L"_NoDate\\%ls",it->name); swprintf(abs,absz,L"%ls\\%ls",g_opt.dst,rel); return 1; }
        if(g_opt.noexif==3){
            if(g_opt.noexifFolder[0]){ swprintf(abs,absz,L"%ls\\%ls",g_opt.noexifFolder,it->name); swprintf(rel,relsz,L"%ls",abs); return 1; }
            swprintf(rel,relsz,L"_NoDate\\%ls",it->name); swprintf(abs,absz,L"%ls\\%ls",g_opt.dst,rel); return 1;
        }
        /* 1 = use file date: fall through with file year/month/day */
    }
    if(it->year==0){ swprintf(rel,relsz,L"_NoDate\\%ls",it->name); swprintf(abs,absz,L"%ls\\%ls",g_opt.dst,rel); return 1; }
    switch(st){
        case 0: swprintf(rel,relsz,L"%04d\\%ls\\%02d\\%ls",it->year,mon,it->day,it->name); break;
        case 1: swprintf(rel,relsz,L"%04d\\%ls\\%ls",it->year,mon,it->name); break;
        case 2: swprintf(rel,relsz,L"%04d\\%ls\\%02d\\%ls\\%ls",it->year,mon,it->day,cam,it->name); break;
        case 3: swprintf(rel,relsz,L"%04d\\%ls",it->year,it->name); break;
        case 4: swprintf(rel,relsz,L"%04d-%02d-%02d\\%ls",it->year,it->month,it->day,it->name); break;
        case 5: swprintf(rel,relsz,L"%04d\\%ls\\%ls\\%ls",it->year,mon,cam,it->name); break;
        case 6: swprintf(rel,relsz,L"%ls\\%04d\\%ls\\%02d\\%ls",cam,it->year,mon,it->day,it->name); break;
        case 7: swprintf(rel,relsz,L"%ls\\%ls",mon,it->name); break; /* Month only */
        case 8: swprintf(rel,relsz,L"%02d\\%ls",it->day,it->name); break; /* Date only */
        case 9: swprintf(rel,relsz,L"%ls\\%04d\\%ls",cam,it->year,it->name); break; /* Camera/Year */
        case 10: swprintf(rel,relsz,L"%ls\\%04d\\%ls\\%ls",cam,it->year,mon,it->name); break; /* Camera/Year/Month */
        case 11: if(g_opt.customTemplate[0]) expand_template(it,rel,relsz); else swprintf(rel,relsz,L"%04d\\%ls\\%02d\\%ls",it->year,mon,it->day,it->name); break; /* Custom template (CLI) */
        default: swprintf(rel,relsz,L"%04d\\%ls\\%02d\\%ls",it->year,mon,it->day,it->name); break;
    }
    swprintf(abs,absz,L"%ls\\%ls",g_opt.dst,rel);
    return 1;
}
/* v1.12 FIX: the old version started at tmp+3, which assumes a drive-letter
   path (C:\...). For a UNC path (\\server\share\...) it tried to create
   "\\se", "\\ser", ... and silently failed, so every COPY/MOVE to a UNC
   destination errored. Now the UNC \\server\share prefix is skipped. */
static int ensure_dir_w(const wchar_t*path){
    wchar_t tmp[1200]; wcsncpy(tmp,path,1199); tmp[1199]=0;
    size_t start=0;
    if(tmp[0]==L'\\' && tmp[1]==L'\\'){
        wchar_t *p=wcschr(tmp+2,L'\\'); if(!p) return 0;
        p=wcschr(p+1,L'\\'); if(!p) return 1; /* just the share root - nothing to create */
        start=(size_t)(p-tmp)+1;
    } else if(tmp[1]==L':' && tmp[2]==L'\\'){ start=3; }
    else if(tmp[0]==L'\\'){ start=1; }
    for(wchar_t*p=tmp+start;*p;p++){ if(*p==L'\\'){ *p=0; CreateDirectoryW(tmp,NULL); *p=L'\\'; } }
    return CreateDirectoryW(tmp,NULL)||GetLastError()==ERROR_ALREADY_EXISTS;
}
static int file_exists_w(const wchar_t*path){ DWORD a=GetFileAttributesW(path); return a!=INVALID_FILE_ATTRIBUTES && !(a&FILE_ATTRIBUTE_DIRECTORY); }
/* cam_match lives in the list-view section below; ProcessCore needs it
   so the camera filter limits COPY/MOVE too, not just the display. */
static int cam_match(const wchar_t *cam);
/* Byte-for-byte content compare (streaming, no whole file in memory).
   v1.13: replaces the old FNV-1a hash check. Used only by
   /dupmatch:contents: a same-named destination file counts as a
   duplicate only when its bytes match the source file exactly. */
static int files_identical_w(const wchar_t*a,const wchar_t*b){
    HANDLE ha=CreateFileW(a,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    HANDLE hb=CreateFileW(b,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
    if(ha==INVALID_HANDLE_VALUE||hb==INVALID_HANDLE_VALUE){
        if(ha!=INVALID_HANDLE_VALUE) CloseHandle(ha);
        if(hb!=INVALID_HANDLE_VALUE) CloseHandle(hb);
        return 0;
    }
    LARGE_INTEGER sa, sb; int same=0;
    if(GetFileSizeEx(ha,&sa) && GetFileSizeEx(hb,&sb) && sa.QuadPart==sb.QuadPart){
        same=1;
        unsigned char ba[65536], bb[65536]; DWORD na=0, nb=0;
        while(same){
            if(!ReadFile(ha,ba,sizeof(ba),&na,NULL)) { same=0; break; }
            if(!ReadFile(hb,bb,sizeof(bb),&nb,NULL)) { same=0; break; }
            if(na!=nb){ same=0; break; }
            if(na==0) break;
            if(memcmp(ba,bb,na)!=0){ same=0; break; }
        }
    }
    CloseHandle(ha); CloseHandle(hb);
    return same;
}

/* ---------- copy / move core (runs on the worker thread in GUI mode) ---------- */
static void ProcessCore(int isMove){
    int dup=g_opt.dup;
    g_ok=0; g_skipped=0; g_renamed=0; g_errors=0;
    /* v1.13: a new batch replaces the Undo journal - only the LAST
       batch can ever be undone, so clear it here and record into it
       as files succeed below. */
    g_undoCount=0; g_undoIsMove=isMove; g_undoAvailable=0;
    InterlockedExchange(&g_progTotal, g_count);
    InterlockedExchange(&g_progDone, 0);
    LogMsg(L"%ls started  -  destination: \"%ls\"%ls", isMove?L"MOVE":L"COPY", g_opt.dst,
        isMove?L"  (direct move, like Windows Explorer)":L"");
    for(int i=0;i<g_count;i++){
        if(g_cancel){ g_cancelled=1; break; }
        FileItem *it=&g_items[i];
        /* Camera filter limits what gets copied/moved, not just what is
           shown: picking "Canon" and pressing COPY copies only Canon
           files. (Before v1.12 the filter only changed the display.) */
        if(!cam_match(it->camera)){ g_skipped++; InterlockedExchange(&g_progDone,i+1); continue; }
        wchar_t rel[1100], destPath[1200];
        if(!build_dest(it,rel,1100,destPath,1200)){ g_skipped++; InterlockedExchange(&g_progDone,i+1); continue; }
        wchar_t folder[1200]; wcsncpy(folder,destPath,1199); wchar_t *sl=wcsrchr(folder,L'\\'); if(sl) *sl=0;
        ensure_dir_w(folder);
        wchar_t finalPath[1200]; wcsncpy(finalPath,destPath,1199);
        /* v1.12 FIX: already in place. If the file's destination path is
           exactly its own path (e.g. re-running COPY/MOVE on a folder that
           was already sorted, with subfolders on), the old code saw the
           file "already exists" at its destination and renamed it to
           _1, _2, ... - that is the rename the user reported. Skip it
           instead: the name stays exactly as it is, nothing is duplicated.
           NOTE: this check must run BEFORE the duplicate handling below,
           because for an in-place file file_exists_w() is true (it is the
           file itself) and the rename branch would fire first. */
        if(!_wcsicmp(it->path,finalPath)){
            g_skipped++; LogMsg(L"SKIP (already sorted): %ls",it->name);
            InterlockedExchange(&g_progDone,i+1); continue;
        }
        if(file_exists_w(finalPath)){
            /* /dupmatch:contents - same name is a duplicate only when the
               contents match too (byte-for-byte). Identical file: skip,
               name stays exact. Different contents: fall through to the
               normal handling (Rename / Overwrite / Duplicates folder). */
            if(g_opt.dupMatchContents){
                if(files_identical_w(it->path,finalPath)){
                    g_skipped++; LogMsg(L"SKIP (identical content): %ls",it->name);
                    InterlockedExchange(&g_progDone,i+1); continue;
                }
            }
            if(dup==1){ g_skipped++; LogMsg(L"SKIP (duplicate): %ls",it->name); InterlockedExchange(&g_progDone,i+1); continue; }
            else if(dup==2){ /* overwrite: fall through */ }
            else if(dup==3){
                wchar_t ddir[1200]; swprintf(ddir,1199,L"%ls\\Duplicates",g_opt.dst); ensure_dir_w(ddir);
                swprintf(finalPath,1199,L"%ls\\%ls",ddir,it->name);
                if(file_exists_w(finalPath)){ g_skipped++; InterlockedExchange(&g_progDone,i+1); continue; }
            } else { /* rename _1, _2 ... (dup==0) */
                wchar_t base[260], ext[32]; const wchar_t *dot=wcsrchr(it->name,L'.');
                if(dot){ size_t bl=dot-it->name; if(bl>250) bl=250; wcsncpy(base,it->name,bl); base[bl]=0; wcsncpy(ext,dot,31); ext[31]=0; }
                else { wcsncpy(base,it->name,259); ext[0]=0; }
                int n=1; do{ swprintf(finalPath,1199,L"%ls\\%ls_%d%ls",folder,base,n,ext); n++; }while(file_exists_w(finalPath)&&n<10000);
                /* v1.12 FIX: if all 9999 _N names are taken, the old code
                   counted the file as renamed and then failed the copy/move
                   anyway. Count it as an error instead, with a clear log. */
                if(file_exists_w(finalPath)){
                    g_errors++; LogMsg(L"ERROR: %ls - no free name (too many duplicates)",it->name);
                    InterlockedExchange(&g_progDone,i+1); continue;
                }
                g_renamed++;
            }
        }
        EnterCriticalSection(&g_csProg);
        wcsncpy(g_curFile, it->name, 299);
        LeaveCriticalSection(&g_csProg);
        /* v1.11: MOVE across drives FIXED (error 17). MoveFileExW without
           MOVEFILE_COPY_ALLOWED fails with ERROR_NOT_SAME_DEVICE (code 17)
           when source and destination are on different drives (e.g. D: ->
           E:). Always pass MOVEFILE_COPY_ALLOWED so cross-drive moves work
           like Windows Explorer (copy + delete internally); same drive is
           still an instant rename. This app does NOT delete files - there
           is no delete option anywhere. */
        int ok=0;
        unsigned long long fsize=0;
        { WIN32_FILE_ATTRIBUTE_DATA fa;
          if(GetFileAttributesExW(it->path,GetFileExInfoStandard,&fa))
              fsize=((unsigned long long)fa.nFileSizeHigh<<32)|fa.nFileSizeLow; }
        if(isMove){
            DWORD mvFlags=MOVEFILE_COPY_ALLOWED | ((dup==2)?MOVEFILE_REPLACE_EXISTING:0);
            if(MoveFileExW(it->path,finalPath,mvFlags)) ok=1;
            else { g_errors++; LogMsg(L"ERROR: %ls (code %lu)",it->name,GetLastError()); }
        } else if(CopyFileW(it->path,finalPath,dup==2?FALSE:TRUE)){
            ok=1;
        } else { g_errors++; LogMsg(L"ERROR: %ls (code %lu)",it->name,GetLastError()); }
        if(ok){
            g_ok++;
            /* v1.13: record the move journal entry for Undo. The size
               is checked again at Undo time, so a file that was edited
               or replaced after the batch is never touched by Undo. */
            if(g_undoCount>=g_undoCap){
                g_undoCap=g_undoCap?g_undoCap*2:256;
                g_undo=(UndoEntry*)realloc(g_undo,g_undoCap*sizeof(UndoEntry));
                if(!g_undo){ g_undoCap=0; g_undoCount=0; }
            }
            if(g_undo){
                UndoEntry *ue=&g_undo[g_undoCount++];
                wcsncpy(ue->src,it->path,511); ue->src[511]=0;
                wcsncpy(ue->dst,finalPath,1199); ue->dst[1199]=0;
                ue->size=fsize;
            }
        }
        InterlockedExchange(&g_progDone,i+1);
    }
    LogMsg(L"%ls finished: %d copied/moved, %d skipped, %d renamed, %d errors.",
        isMove?L"MOVE":L"COPY", g_ok, g_skipped, g_renamed, g_errors);
}

/* ---------- worker threads ---------- */
static DWORD WINAPI ScanThreadProc(LPVOID p){
    (void)p;
    g_workStart=GetTickCount();
    ScanCore();
    if(g_cancel) g_cancelled=1;
    PostMessageW(g_hwnd,WM_APP_WORKDONE,0,0);
    return 0;
}
static DWORD WINAPI ProcessThreadProc(LPVOID p){
    (void)p;
    g_workStart=GetTickCount();
    ProcessCore(g_procIsMove);
    PostMessageW(g_hwnd,WM_APP_WORKDONE,0,0);
    return 0;
}

/* ---------- v1.13: Undo Last Copy/Move ----------
   Runs on the worker thread like COPY/MOVE. Reverses ONLY the last
   batch, from the in-memory move journal:
   - after COPY: delete the destination copy, but only if it still
     exists and its size still matches what was recorded (an edited
     or replaced file is skipped, never touched).
   - after MOVE: move the file back from the destination to the
     original source path, but only if the destination still exists,
     the source does NOT already exist, and the size still matches.
   A file overwritten in Overwrite mode is NOT restored - the old
   file at the destination was already lost when the batch ran, and
   Undo cannot bring it back (same as the reference app). */
static int file_size_w(const wchar_t*path, unsigned long long *out){
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if(!GetFileAttributesExW(path,GetFileExInfoStandard,&fa)) return 0;
    *out=((unsigned long long)fa.nFileSizeHigh<<32)|fa.nFileSizeLow;
    return 1;
}
static void UndoCore(void){
    g_undoDone=0; g_undoSkipped=0;
    InterlockedExchange(&g_progTotal, g_undoCount);
    InterlockedExchange(&g_progDone, 0);
    LogMsg(L"UNDO started  -  %d file(s) in the last batch (%ls).",
        g_undoCount, g_undoIsMove?L"MOVE":L"COPY");
    for(int i=0;i<g_undoCount;i++){
        if(g_cancel){ g_cancelled=1; break; }
        UndoEntry *ue=&g_undo[i];
        EnterCriticalSection(&g_csProg);
        wcsncpy(g_curFile, wcsrchr(ue->dst,L'\\')?wcsrchr(ue->dst,L'\\')+1:ue->dst, 299);
        LeaveCriticalSection(&g_csProg);
        unsigned long long sz=0;
        int ok=0;
        if(g_undoIsMove){
            /* move back: destination must exist, source must not */
            if(file_exists_w(ue->dst) && !file_exists_w(ue->src)
               && file_size_w(ue->dst,&sz) && sz==ue->size){
                wchar_t sdir[1200]; wcsncpy(sdir,ue->src,1199); sdir[1199]=0;
                wchar_t *sl=wcsrchr(sdir,L'\\'); if(sl) *sl=0;
                ensure_dir_w(sdir);
                if(MoveFileExW(ue->dst,ue->src,MOVEFILE_COPY_ALLOWED)) ok=1;
                else LogMsg(L"UNDO SKIP: %ls (code %lu)",ue->dst,GetLastError());
            } else {
                LogMsg(L"UNDO SKIP: %ls - destination missing, source already exists, or size changed",ue->dst);
            }
        } else {
            /* copy undo: delete the destination copy if unchanged */
            if(file_exists_w(ue->dst) && file_size_w(ue->dst,&sz) && sz==ue->size){
                if(DeleteFileW(ue->dst)) ok=1;
                else LogMsg(L"UNDO SKIP: %ls (code %lu)",ue->dst,GetLastError());
            } else {
                LogMsg(L"UNDO SKIP: %ls - destination missing or changed",ue->dst);
            }
        }
        if(ok) g_undoDone++; else g_undoSkipped++;
        InterlockedExchange(&g_progDone,i+1);
    }
    LogMsg(L"UNDO finished: %d restored/removed, %d skipped.",g_undoDone,g_undoSkipped);
    /* Undo consumes the journal: only the last batch can be undone,
       and only once. */
    g_undoCount=0; g_undoAvailable=0;
}
static DWORD WINAPI UndoThreadProc(LPVOID p){
    (void)p;
    g_workStart=GetTickCount();
    UndoCore();
    PostMessageW(g_hwnd,WM_APP_WORKDONE,0,0);
    return 0;
}

/* ---------- UI helpers ---------- */
static HWND mk_label(int x,int y,int w,int h,const wchar_t*txt){
    HWND c=CreateWindowExW(0,L"STATIC",txt,WS_CHILD|WS_VISIBLE,x,y,w,h,g_hwnd,0,g_hInst,0);
    SendMessageW(c,WM_SETFONT,(WPARAM)g_font,1); return c;
}
static HWND mk_edit(int x,int y,int w,int h,int id){
    HWND c=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL,x,y,w,h,g_hwnd,(HMENU)(INT_PTR)id,g_hInst,0);
    SendMessageW(c,WM_SETFONT,(WPARAM)g_font,1); return c;
}
static HWND mk_button(int x,int y,int w,int h,const wchar_t*txt,int id){
    /* All buttons are owner-drawn: dark slate for small buttons, accent
       colours for FIND / COPY / MOVE (see DrawOwnerButton). This is what
       stops Windows painting plain grey buttons on a dark window. */
    HWND c=CreateWindowExW(0,L"BUTTON",txt,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_OWNERDRAW,x,y,w,h,g_hwnd,(HMENU)(INT_PTR)id,g_hInst,0);
    SendMessageW(c,WM_SETFONT,(WPARAM)g_font,1); return c;
}
static HWND mk_check(int x,int y,int w,int h,const wchar_t*txt,int id,int checked){
    HWND c=CreateWindowExW(0,L"BUTTON",txt,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_AUTOCHECKBOX,x,y,w,h,g_hwnd,(HMENU)(INT_PTR)id,g_hInst,0);
    SendMessageW(c,WM_SETFONT,(WPARAM)g_fontSmall,1); SendMessageW(c,BM_SETCHECK,checked?BST_CHECKED:BST_UNCHECKED,0); return c;
}
static HWND mk_combo(int x,int y,int w,int id){
    HWND c=CreateWindowExW(0,L"COMBOBOX",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|CBS_DROPDOWNLIST|WS_VSCROLL,x,y,w,200,g_hwnd,(HMENU)(INT_PTR)id,g_hInst,0);
    SendMessageW(c,WM_SETFONT,(WPARAM)g_font,1); return c;
}
static HWND mk_group(int x,int y,int w,int h,const wchar_t*txt){
    HWND c=CreateWindowExW(0,L"BUTTON",txt,WS_CHILD|WS_VISIBLE|BS_GROUPBOX,x,y,w,h,g_hwnd,0,g_hInst,0);
    SendMessageW(c,WM_SETFONT,(WPARAM)g_fontBold,1); return c;
}

/* Modern folder picker: IFileOpenDialog with FOS_PICKFOLDERS. */
static void UpdatePreview(void);
static int pick_folder_w(HWND owner, wchar_t *out, int outsz){
    IFileOpenDialog *dlg=NULL;
    HRESULT hr=CoCreateInstance(&CLSID_FileOpenDialog,NULL,CLSCTX_INPROC_SERVER,&IID_IFileOpenDialog,(void**)&dlg);
    if(FAILED(hr)||!dlg) return 0;
    DWORD opts=0; dlg->lpVtbl->GetOptions(dlg,&opts);
    dlg->lpVtbl->SetOptions(dlg, opts|FOS_PICKFOLDERS|FOS_FORCEFILESYSTEM|FOS_PATHMUSTEXIST);
    hr=dlg->lpVtbl->Show(dlg, owner);
    int ok=0;
    if(SUCCEEDED(hr)){
        IShellItem *item=NULL;
        if(SUCCEEDED(dlg->lpVtbl->GetResult(dlg,&item))){
            LPWSTR p=NULL;
            if(SUCCEEDED(item->lpVtbl->GetDisplayName(item,SIGDN_FILESYSPATH,&p))){
                wcsncpy(out,p,outsz-1); out[outsz-1]=0; CoTaskMemFree(p); ok=1;
            }
            item->lpVtbl->Release(item);
        }
    }
    dlg->lpVtbl->Release(dlg);
    return ok;
}
static void browse_folder(HWND hEdit){
    wchar_t path[1024]=L"";
    if(pick_folder_w(g_hwnd,path,1024)){ SetWindowTextW(hEdit,path); UpdatePreview(); }
}
static void LoadOptionsFromUI(void){
    GetWindowTextW(g_hSrc,g_opt.src,1024);
    GetWindowTextW(g_hDst,g_opt.dst,1024);
    g_opt.structure=(int)SendMessageW(g_hStruct,CB_GETCURSEL,0,0); if(g_opt.structure<0) g_opt.structure=0;
    g_opt.dup=(int)SendMessageW(g_hDup,CB_GETCURSEL,0,0); if(g_opt.dup<0) g_opt.dup=0;
    g_opt.noexif=(int)SendMessageW(g_hNoExif,CB_GETCURSEL,0,0); if(g_opt.noexif<0) g_opt.noexif=0;
    GetWindowTextW(g_hNoExifEdit,g_opt.noexifFolder,1024);
    g_opt.subfolders=IsDlgButtonChecked(g_hwnd,ID_SUBFOLDERS)==BST_CHECKED;
    g_opt.monthName=(IsDlgButtonChecked(g_hwnd,ID_MONTHFMT)==BST_CHECKED);
    g_opt.rangeOn=IsDlgButtonChecked(g_hwnd,ID_RANGE_CHK)==BST_CHECKED;
    if(g_opt.rangeOn){ SendMessageW(g_hFrom,DTM_GETSYSTEMTIME,0,(LPARAM)&g_opt.from); SendMessageW(g_hTo,DTM_GETSYSTEMTIME,0,(LPARAM)&g_opt.to); }
    g_opt.camMask=g_camMask;
    g_monthName=g_opt.monthName; g_rangeOn=g_opt.rangeOn; g_from=g_opt.from; g_to=g_opt.to;
}
static void RebuildStructCombo(void){
    if(!g_hStruct) return;
    int sel=(int)SendMessageW(g_hStruct,CB_GETCURSEL,0,0);
    SendMessageW(g_hStruct,CB_RESETCONTENT,0,0);
    wchar_t mon[16]; month_str(1,mon,16);
    wchar_t b[256];
    swprintf(b,255,L"Year \\ Month \\ Date Taken   -   2024\\%ls\\15",mon); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Year \\ Month only   -   2024\\%ls",mon); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Year \\ Month \\ Date \\ Camera Model   -   2024\\%ls\\15\\Canon EOS R6",mon); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Year only   -   2024"); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Year-Month-Date   -   2024-01-15"); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Year \\ Month \\ Camera Model   -   2024\\%ls\\Canon EOS R6",mon); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Camera Model \\ Year \\ Month \\ Date   -   Canon EOS R6\\2024\\%ls\\15",mon); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Month only   -   %ls",mon); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Date only   -   15"); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Camera Model \\ Year   -   Canon EOS R6\\2024"); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    swprintf(b,255,L"Camera Model \\ Year \\ Month   -   Canon EOS R6\\2024\\%ls",mon); SendMessageW(g_hStruct,CB_ADDSTRING,0,(LPARAM)b);
    if(sel<0||sel>10) sel=0;
    SendMessageW(g_hStruct,CB_SETCURSEL,sel,0);
}
static void UpdatePreview(void){
    if(!g_hPreview) return;
    LoadOptionsFromUI();
    wchar_t dst[1024], buf[1400];
    GetWindowTextW(g_hDst,dst,1024);
    if(!dst[0]){ SetWindowTextW(g_hPreview,L"Destination\\2024\\01\\15\\IMG_4822.jpg"); return; }
    FileItem tmp; memset(&tmp,0,sizeof(tmp));
    wcscpy(tmp.name,L"IMG_4822.jpg"); wcscpy(tmp.camera,L"Canon EOS R6");
    tmp.hasExif=1; tmp.year=2024; tmp.month=1; tmp.day=15;
    wchar_t rel[1100], abs[1200];
    build_dest(&tmp,rel,1100,abs,1200);
    swprintf(buf,1399,L"%ls",abs);
    SetWindowTextW(g_hPreview,buf);
    if(g_hStatusPath){ SetWindowTextW(g_hStatusPath,abs); }
}

/* ---------- virtual list view ---------- */
/* v1.13: multi-select camera filter. g_camMask bits 0..5 = Canon,
   Nikon, Apple, Sony, Fujifilm, Panasonic; 0x3F = all makes.
   A file matches if its camera string contains any selected make
   (case-insensitive); the old single-select camSel is gone. */
static int cam_match(const wchar_t *cam){
    if(g_camMask==0x3F) return 1;
    if(g_camMask==0) return 0;
    wchar_t a[64];
    wcsncpy(a,cam,63); a[63]=0; lower_w(a);
    for(int i=0;i<N_CAM;i++){
        if(g_camMask & (1<<i)){
            wchar_t b[64]; wcsncpy(b,CAM_MAKES[i],63); b[63]=0; lower_w(b);
            if(wcsstr(a,b)) return 1;
        }
    }
    return 0;
}
static void RebuildView(void){
    if(!g_hList) return;
    if(g_working==1) return; /* scan thread owns g_items right now */
    if(g_viewCap<g_count+1){ g_viewCap=g_count+1; g_viewIdx=(int*)realloc(g_viewIdx,g_viewCap*sizeof(int)); }
    g_viewCount=0;
    for(int i=0;i<g_count;i++){
        FileItem *it=&g_items[i];
        if(g_filter==1 && !it->hasExif) continue;
        if(g_filter==2 && it->hasExif) continue;
        if(!cam_match(it->camera)) continue;
        g_viewIdx[g_viewCount++]=i;
    }
    ListView_SetItemCount(g_hList,g_viewCount);
    wchar_t cnt[256];
    swprintf(cnt,255,L"Found: %d files  |  With EXIF date: %d  |  Without EXIF: %d",g_count,g_withCount,g_withoutCount);
    SetWindowTextW(g_hCount,cnt);
    InvalidateRect(g_hList,NULL,TRUE);
}
static int cmp_items(const void *a, const void *b){
    const FileItem *x=(const FileItem*)a,*y=(const FileItem*)b; int r=0;
    switch(g_sortCol){
        case 0: r=_wcsicmp(x->name,y->name); break;
        case 1: r=wcscmp(x->dateStr,y->dateStr); break;
        case 2: r=_wcsicmp(x->camera,y->camera); break;
        case 3: { wchar_t rx[1100], ax[1200], ry[1100], ay[1200];
                  build_dest((FileItem*)x,rx,1100,ax,1200); build_dest((FileItem*)y,ry,1100,ay,1200);
                  r=_wcsicmp(ax,ay); break; }
        case 4: r=(x->hasExif - y->hasExif); break;
        default: r=0;
    }
    if(r==0) r=(x->id - y->id);
    return r*g_sortDir;
}
static void SortList(int col){
    if(g_working) return;
    if(col==g_sortCol) g_sortDir=-g_sortDir; else { g_sortCol=col; g_sortDir=1; }
    if(g_count>1) qsort(g_items,g_count,sizeof(FileItem),cmp_items);
    RebuildView();
}
static FileItem* SelectedItem(void){
    if(!g_hList) return NULL;
    int sel=ListView_GetNextItem(g_hList,-1,LVNI_SELECTED);
    if(sel<0||sel>=g_viewCount) return NULL;
    return &g_items[g_viewIdx[sel]];
}
static void OpenSelected(void){
    FileItem *it=SelectedItem();
    if(it) ShellExecuteW(NULL,L"open",it->path,NULL,NULL,SW_SHOW);
}

/* ---------- CSV export ---------- */
static void csv_write_field(HANDLE h, const wchar_t *s){
    int need=0; for(const wchar_t*p=s;*p;p++) if(*p==L','||*p==L'"'||*p==L'\n'||*p==L'\r') need=1;
    char u8[2600]; w2u(s,u8,sizeof(u8));
    DWORD w=0;
    if(!need){ WriteFile(h,u8,(DWORD)strlen(u8),&w,NULL); return; }
    WriteFile(h,"\"",1,&w,NULL);
    for(char*p=u8;*p;p++){ if(*p=='"') WriteFile(h,"\"\"",2,&w,NULL); else WriteFile(h,p,1,&w,NULL); }
    WriteFile(h,"\"",1,&w,NULL);
}
static void ExportCSV(void){
    if(g_count==0){ MessageBoxW(g_hwnd,L"Click FIND FILES first - there is nothing to export yet.",APP_NAME,MB_ICONWARNING|MB_OK); return; }
    wchar_t fn[1024]=L"MomentOrganizer-scan.csv";
    OPENFILENAMEW ofn; memset(&ofn,0,sizeof(ofn));
    ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=g_hwnd;
    ofn.lpstrFilter=L"CSV files (*.csv)\0*.csv\0All files (*.*)\0*.*\0";
    ofn.lpstrFile=fn; ofn.nMaxFile=1024; ofn.lpstrDefExt=L"csv";
    ofn.Flags=OFN_OVERWRITEPROMPT|OFN_PATHMUSTEXIST;
    if(!GetSaveFileNameW(&ofn)) return;
    HANDLE h=CreateFileW(fn,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE){ MessageBoxW(g_hwnd,L"Could not create the CSV file.",APP_NAME,MB_ICONWARNING|MB_OK); return; }
    DWORD w=0; const unsigned char bom[3]={0xEF,0xBB,0xBF}; WriteFile(h,bom,3,&w,NULL);
    const wchar_t *hdr[]={L"File",L"Date Taken",L"Camera",L"Destination",L"Status"};
    for(int c=0;c<5;c++){ if(c) WriteFile(h,",",1,&w,NULL); csv_write_field(h,hdr[c]); }
    WriteFile(h,"\r\n",2,&w,NULL);
    for(int v=0;v<g_viewCount;v++){
        FileItem *it=&g_items[g_viewIdx[v]];
        wchar_t rel[1100], abs[1200]; build_dest(it,rel,1100,abs,1200);
        const wchar_t *cols[5]={ it->name, it->hasExif?it->dateStr:L"No EXIF", it->camera, abs[0]?abs:L"(skipped)", it->hasExif?L"OK":L"No EXIF" };
        for(int c=0;c<5;c++){ if(c) WriteFile(h,",",1,&w,NULL); csv_write_field(h,cols[c]); }
        WriteFile(h,"\r\n",2,&w,NULL);
    }
    CloseHandle(h);
    wchar_t msg[1200]; swprintf(msg,1199,L"Exported %d row(s) to:\n%ls",g_viewCount,fn);
    MessageBoxW(g_hwnd,msg,APP_NAME,MB_ICONINFORMATION|MB_OK);
    LogMsg(L"CSV export: %d row(s) -> \"%ls\"",g_viewCount,fn);
}

/* ---------- working UI: progress, elapsed, ETA, cancel ---------- */
static void SetWorkingUI(int working){
    EnableWindow(g_hFind,!working);
    EnableWindow(g_hCopy,!working);
    EnableWindow(g_hMove,!working);
    EnableWindow(g_hExport,!working);
    if(g_hUndo) EnableWindow(g_hUndo,!working);
    EnableWindow(g_hCancel,working);
    if(g_hList) EnableWindow(g_hList,!working);
    if(working){ SetTimer(g_hwnd,ID_TIMER_PROG,200,NULL); }
    else { KillTimer(g_hwnd,ID_TIMER_PROG); }
}
static void UpdateProgressUI(void){
    if(!g_working) return;
    long done=(long)g_progDone, total=(long)g_progTotal;
    DWORD elapsed=GetTickCount()-g_workStart;
    wchar_t el[16], eta[16], dn[32], tn[32];
    fmt_time(elapsed,el,16); fmt_num(done,dn,32); fmt_num(total,tn,32);
    wchar_t cur[300];
    EnterCriticalSection(&g_csProg); wcsncpy(cur,g_curFile,299); LeaveCriticalSection(&g_csProg);
    wchar_t buf[1200];
    if(g_working==1){
        SendMessageW(g_hProgress,PBM_SETMARQUEE,TRUE,0);
        swprintf(buf,1199,L"Scanning...  %ls file(s) found  |  elapsed %ls  |  %ls",dn,el,cur);
        SetWindowTextW(g_hWorkLabel,buf);
    } else {
        SendMessageW(g_hProgress,PBM_SETMARQUEE,FALSE,0);
        SendMessageW(g_hProgress,PBM_SETRANGE32,0,total>0?total:1);
        SendMessageW(g_hProgress,PBM_SETPOS,done,0);
        int pct = total>0 ? (int)(done*100/total) : 0;
        if(done>0 && total>done){
            DWORD etaMs=(DWORD)((long long)elapsed*(total-done)/done);
            fmt_time(etaMs,eta,16);
        } else wcscpy(eta,L"00:00");
        swprintf(buf,1199,L"%ls  %ls / %ls  (%d%%)  |  elapsed %ls  |  ETA %ls  |  %ls",
            g_working==3?L"Undoing...":(g_procIsMove?L"Moving...":L"Copying..."),dn,tn,pct,el,eta,cur);
        SetWindowTextW(g_hWorkLabel,buf);
    }
    DrainLog();
}
static void StartScan(void){
    if(g_working) return;
    /* v1.13: FIND hides Undo (like the reference app) - the old results
       are stale. Except the automatic re-scan right after a MOVE,
       which must NOT hide the Undo button for that batch. */
    if(!g_keepUndo){ g_undoAvailable=0; g_undoCount=0; if(g_hUndo) ShowWindow(g_hUndo,SW_HIDE); }
    g_keepUndo=0;
    LoadOptionsFromUI();
    if(!g_opt.src[0]){ MessageBoxW(g_hwnd,L"Please choose a Source folder first.",APP_NAME,MB_ICONWARNING|MB_OK); return; }
    DWORD a=GetFileAttributesW(g_opt.src);
    if(a==INVALID_FILE_ATTRIBUTES||!(a&FILE_ATTRIBUTE_DIRECTORY)){ MessageBoxW(g_hwnd,L"Source folder does not exist.",APP_NAME,MB_ICONWARNING|MB_OK); return; }
    g_cancel=0; g_cancelled=0; g_working=1;
    ListView_SetItemCount(g_hList,0);
    SetWindowTextW(g_hStatus,L"Scanning... reading EXIF dates...");
    SetWindowTextW(g_hWorkLabel,L"Scanning...");
    SetWorkingUI(1);
    LogMsg(L"FIND: scanning \"%ls\" (subfolders: %ls)...",g_opt.src,g_opt.subfolders?L"yes":L"no");
    g_hThread=CreateThread(NULL,0,ScanThreadProc,NULL,0,NULL);
    if(!g_hThread){ g_working=0; SetWorkingUI(0); MessageBoxW(g_hwnd,L"Could not start the scan thread.",APP_NAME,MB_ICONWARNING|MB_OK); }
}
static void StartProcess(int isMove){
    if(g_working) return;
    if(g_count==0){ MessageBoxW(g_hwnd,L"Click FIND FILES first.",APP_NAME,MB_ICONWARNING|MB_OK); return; }
    LoadOptionsFromUI();
    if(!g_opt.dst[0]){ MessageBoxW(g_hwnd,L"Please choose a Destination folder first.",APP_NAME,MB_ICONWARNING|MB_OK); return; }
    /* v1.12 FIX: destination pre-flight. If the destination folder cannot
       be created or reached (drive not connected, no permission, bad path),
       stop NOW with one clear message instead of one cryptic error per
       file (the lesson of the 177-error run). Same check for a
       user-defined No-EXIF folder when that option is selected. */
    {
        wchar_t err[1400];
        ensure_dir_w(g_opt.dst);
        DWORD da=GetFileAttributesW(g_opt.dst);
        if(da==INVALID_FILE_ATTRIBUTES||!(da&FILE_ATTRIBUTE_DIRECTORY)){
            swprintf(err,1399,L"Cannot create or access the Destination folder:\n%ls\n\nCheck that the drive is connected and that you have permission to write there.",g_opt.dst);
            MessageBoxW(g_hwnd,err,APP_NAME,MB_ICONWARNING|MB_OK); return;
        }
        if(g_opt.noexif==3 && g_opt.noexifFolder[0]){
            ensure_dir_w(g_opt.noexifFolder);
            DWORD na=GetFileAttributesW(g_opt.noexifFolder);
            if(na==INVALID_FILE_ATTRIBUTES||!(na&FILE_ATTRIBUTE_DIRECTORY)){
                swprintf(err,1399,L"Cannot create or access the No-EXIF folder:\n%ls\n\nCheck that the drive is connected and that you have permission to write there.",g_opt.noexifFolder);
                MessageBoxW(g_hwnd,err,APP_NAME,MB_ICONWARNING|MB_OK); return;
            }
        }
    }
    g_cancel=0; g_cancelled=0; g_procIsMove=isMove; g_working=2;
    /* v1.13: a new batch replaces the Undo opportunity for the old one. */
    g_undoAvailable=0; g_undoCount=0; if(g_hUndo) ShowWindow(g_hUndo,SW_HIDE);
    SetWindowTextW(g_hStatus,isMove?L"Moving...":L"Copying...");
    SetWorkingUI(1);
    g_hThread=CreateThread(NULL,0,ProcessThreadProc,NULL,0,NULL);
    if(!g_hThread){ g_working=0; SetWorkingUI(0); MessageBoxW(g_hwnd,L"Could not start the worker thread.",APP_NAME,MB_ICONWARNING|MB_OK); }
}
/* v1.13: start Undo of the last COPY/MOVE batch (GUI only, same session). */
static void StartUndo(void){
    if(g_working) return;
    if(!g_undoAvailable || g_undoCount==0){ MessageBoxW(g_hwnd,L"There is nothing to undo - run COPY or MOVE first.",APP_NAME,MB_ICONINFORMATION|MB_OK); return; }
    if(MessageBoxW(g_hwnd,
        g_undoIsMove?
        L"Undo the last MOVE? The files will be moved back to where they came from.\nFiles that were changed, or whose original place is taken, will be skipped.":
        L"Undo the last COPY? The copies created by that batch will be deleted from the destination.\nFiles that were changed after the batch will be skipped.",
        APP_NAME,MB_YESNO|MB_ICONQUESTION)!=IDYES) return;
    g_cancel=0; g_cancelled=0; g_working=3;
    if(g_hUndo) ShowWindow(g_hUndo,SW_HIDE);
    SetWindowTextW(g_hStatus,L"Undoing...");
    SetWorkingUI(1);
    g_hThread=CreateThread(NULL,0,UndoThreadProc,NULL,0,NULL);
    if(!g_hThread){ g_working=0; SetWorkingUI(0); MessageBoxW(g_hwnd,L"Could not start the undo thread.",APP_NAME,MB_ICONWARNING|MB_OK); }
}
static void OnWorkDone(void){
    int was=g_working;
    g_working=0;
    /* v1.12 FIX: take the finished worker's handle NOW. The old code closed
       g_hThread at the end, but after a MOVE it calls StartScan() first,
       which overwrites g_hThread with the NEW scan thread - so it closed
       the handle of a thread that was still running (and never waited for
       it on window close). */
    HANDLE doneThread=g_hThread; g_hThread=NULL;
    SetWorkingUI(0);
    SendMessageW(g_hProgress,PBM_SETMARQUEE,FALSE,0);
    SendMessageW(g_hProgress,PBM_SETPOS,0,0);
    DrainLog();
    if(was==1){
        RebuildView();
        wchar_t st[256];
        if(g_cancelled) swprintf(st,255,L"Scan cancelled  -  %d file(s) found so far",g_count);
        else swprintf(st,255,L"Ready  -  %d file(s) listed",g_viewCount);
        SetWindowTextW(g_hStatus,st);
        SetWindowTextW(g_hWorkLabel,g_cancelled?L"Scan cancelled.":L"Scan complete.");
        LogMsg(L"FIND: scanned \"%ls\"  -  %d file(s), %d with EXIF date, %d without.",g_opt.src,g_count,g_withCount,g_withoutCount);
        DrainLog();
        if(g_count==0 && !g_cancelled)
            MessageBoxW(g_hwnd,L"No matching photo/video files found in the source folder.\nCheck the File Types and the Include subfolders option.",APP_NAME,MB_ICONINFORMATION|MB_OK);
    } else if(was==2){
        wchar_t sum[512];
        swprintf(sum,511,L"%ls finished: %d copied/moved, %d skipped, %d renamed, %d errors.",
            g_procIsMove?L"MOVE":L"COPY",g_ok,g_skipped,g_renamed,g_errors);
        if(g_cancelled){ wchar_t c2[600]; swprintf(c2,599,L"Cancelled. %ls",sum); wcscpy(sum,c2); }
        SetWindowTextW(g_hStatus,sum);
        SetWindowTextW(g_hWorkLabel,sum);
        LogMsg(L"%ls",sum);
        DrainLog();
        MessageBoxW(g_hwnd,sum,APP_NAME,MB_ICONINFORMATION|MB_OK);
        /* v1.13: the batch finished - the Undo button appears now (like
           the reference app: hidden until a batch finishes). Only when
           something actually succeeded, and only for this batch. */
        if(g_ok>0 && !g_cancelled && g_undoCount>0){
            g_undoAvailable=1;
            if(g_hUndo) ShowWindow(g_hUndo,SW_SHOW);
        }
        if(g_procIsMove && !g_cancelled){
            /* refresh the list: the moved files are gone from the source.
               This automatic re-scan must NOT hide the Undo button. */
            g_keepUndo=1;
            StartScan();
        }
    } else if(was==3){
        /* v1.13: Undo finished. The button hides again - Undo is
           one-shot, for the last batch only. */
        wchar_t sum[512];
        swprintf(sum,511,L"Undo finished: %d restored/removed, %d skipped.",
            g_undoDone,g_undoSkipped);
        if(g_cancelled){ wchar_t c2[600]; swprintf(c2,599,L"Cancelled. %ls",sum); wcscpy(sum,c2); }
        SetWindowTextW(g_hStatus,sum);
        SetWindowTextW(g_hWorkLabel,sum);
        LogMsg(L"%ls",sum);
        DrainLog();
        if(g_hUndo) ShowWindow(g_hUndo,SW_HIDE);
        MessageBoxW(g_hwnd,sum,APP_NAME,MB_ICONINFORMATION|MB_OK);
    }
    if(doneThread){ CloseHandle(doneThread); }
}

/* ---------- owner-drawn buttons ---------- */
static void DrawOwnerButton(LPDRAWITEMSTRUCT d,int kind){
    /* kind 0=FIND solid accent, 1=COPY solid accent, 2=MOVE amber fill,
       3=small button (theme-aware). Colours come from g_th (preview tokens).
       COPY/MOVE carry a second line of subtext in normal sentence case. */
    COLORREF bg, border, txt, sub;
    if(kind==0||kind==1){ bg=g_th.accent; border=g_th.accent; txt=g_th.accentInk; sub=g_th.accentInk; }
    else if(kind==2){ bg=g_th.amberBg; border=g_th.amber; txt=g_dark?g_th.amber:RGB(146,64,14); sub=g_dark?g_th.amber:RGB(146,64,14); }
    else { bg=g_th.smallBg; border=g_th.smallBorder; txt=g_th.smallInk; sub=g_th.smallInk; }
    if(d->itemState & ODS_SELECTED){
        bg=RGB((GetRValue(bg)*3)/4,(GetGValue(bg)*3)/4,(GetBValue(bg)*3)/4);
    }
    if(d->itemState & ODS_DISABLED){
        bg=g_th.win; border=g_th.line2; txt=g_th.muted; sub=g_th.muted;
    }
    HBRUSH bgBr=CreateSolidBrush(g_th.win);
    FillRect(d->hDC,&d->rcItem,bgBr); DeleteObject(bgBr);
    HBRUSH br=CreateSolidBrush(bg);
    HPEN pen=CreatePen(PS_SOLID,kind==2?2:1,border);
    HBRUSH oldBr=(HBRUSH)SelectObject(d->hDC,br);
    HPEN oldPen=(HPEN)SelectObject(d->hDC,pen);
    RoundRect(d->hDC,d->rcItem.left,d->rcItem.top,d->rcItem.right-1,d->rcItem.bottom-1,8,8);
    SelectObject(d->hDC,oldBr); SelectObject(d->hDC,oldPen);
    DeleteObject(br); DeleteObject(pen);
    wchar_t txtbuf[200]; GetWindowTextW(d->hwndItem,txtbuf,200);
    wchar_t *nl=wcschr(txtbuf,L'\n');
    SetBkMode(d->hDC,TRANSPARENT);
    if(nl && (kind==1||kind==2)){
        *nl=0;
        RECT r1=d->rcItem; r1.top+=4; r1.bottom=r1.top+(d->rcItem.bottom-d->rcItem.top)/2;
        RECT r2=d->rcItem; r2.top=r1.bottom-2; r2.bottom-=5;
        HFONT oldF=(HFONT)SelectObject(d->hDC,g_fontBold);
        SetTextColor(d->hDC,txt);
        DrawTextW(d->hDC,txtbuf,-1,&r1,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        SelectObject(d->hDC,g_fontSmall);
        SetTextColor(d->hDC,sub);
        DrawTextW(d->hDC,nl+1,-1,&r2,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        SelectObject(d->hDC,oldF);
    } else {
        HFONT f = (kind<=2)?g_fontBold:g_fontSmall;
        HFONT oldF=(HFONT)SelectObject(d->hDC,f);
        SetTextColor(d->hDC,txt);
        RECT rc=d->rcItem; rc.left+=8; rc.right-=8;
        DrawTextW(d->hDC,txtbuf,-1,&rc,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        SelectObject(d->hDC,oldF);
    }
}
/* Header subclass: paint the list header in theme colours. */
static LRESULT CALLBACK HeaderSubclass(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR ref){
    (void)id; (void)ref;
    if(msg==WM_PAINT){
        PAINTSTRUCT ps; HDC hdc=BeginPaint(h,&ps);
        RECT rc; GetClientRect(h,&rc);
        HBRUSH br=CreateSolidBrush(g_th.headerBg);
        FillRect(hdc,&rc,br); DeleteObject(br);
        int count=(int)SendMessageW(h,HDM_GETITEMCOUNT,0,0);
        HFONT oldF=(HFONT)SelectObject(hdc,g_fontSmallBold);
        SetBkMode(hdc,TRANSPARENT); SetTextColor(hdc,g_th.headerInk);
        for(int i=0;i<count;i++){
            RECT irc; Header_GetItemRect(h,i,&irc);
            wchar_t txt[64]; HDITEMW hi; memset(&hi,0,sizeof(hi));
            hi.mask=HDI_TEXT; hi.pszText=txt; hi.cchTextMax=64;
            Header_GetItem(h,i,&hi);
            RECT tr=irc; tr.left+=10; tr.right-=4;
            DrawTextW(hdc,txt,-1,&tr,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            HPEN pen=CreatePen(PS_SOLID,1,g_th.line2);
            HPEN oldPen=(HPEN)SelectObject(hdc,pen);
            MoveToEx(hdc,irc.right-1,irc.top,NULL); LineTo(hdc,irc.right-1,irc.bottom);
            MoveToEx(hdc,irc.left,irc.bottom-1,NULL); LineTo(hdc,irc.right,irc.bottom-1);
            SelectObject(hdc,oldPen); DeleteObject(pen);
        }
        SelectObject(hdc,oldF);
        EndPaint(h,&ps);
        return 0;
    }
    return DefSubclassProc(h,msg,wp,lp);
}

/* ---------- dark-mode face painting (v1.8) ----------
   Combo boxes and date pickers are painted by the Windows visual
   styles, so WM_CTLCOLOR cannot darken their closed face - on real
   Windows in dark mode they stayed WHITE (the bug in the user's
   screenshot). In dark mode only, subclass them and paint the face
   ourselves in the theme colours; in light mode everything goes
   through DefSubclassProc, so light mode is pixel-identical to v1.7.
   The dropdown list itself was already dark: it goes through
   WM_CTLCOLORLISTBOX (dark brush + light text). The group-box title
   straddled the border and looked clipped, so in dark mode the group
   box is painted as a panel with the title fully inside the top edge. */
static void DrawDarkChevron(HDC hdc, RECT rc, COLORREF col){
    int cx=(rc.left+rc.right)/2, cy=(rc.top+rc.bottom)/2;
    POINT pts[3]={{cx-5,cy-2},{cx+5,cy-2},{cx,cy+3}};
    HBRUSH br=CreateSolidBrush(col);
    HPEN pen=CreatePen(PS_SOLID,1,col);
    HBRUSH oldBr=(HBRUSH)SelectObject(hdc,br);
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    Polygon(hdc,pts,3);
    SelectObject(hdc,oldBr); SelectObject(hdc,oldPen);
    DeleteObject(br); DeleteObject(pen);
}
static void PaintDarkFace(HWND h, HDC hdc, const wchar_t *txt){
    RECT rc; GetClientRect(h,&rc);
    HBRUSH bg=CreateSolidBrush(g_th.editBg);
    FillRect(hdc,&rc,bg); DeleteObject(bg);
    /* 1px border: accent while focused, otherwise the theme line. */
    HPEN pen=CreatePen(PS_SOLID,1,(GetFocus()==h)?g_th.accent:g_th.line2);
    HBRUSH oldBr=(HBRUSH)SelectObject(hdc,GetStockObject(NULL_BRUSH));
    HPEN oldPen=(HPEN)SelectObject(hdc,pen);
    Rectangle(hdc,rc.left,rc.top,rc.right-1,rc.bottom-1);
    SelectObject(hdc,oldBr); SelectObject(hdc,oldPen); DeleteObject(pen);
    /* Text, vertically centred, 8px left padding, chevron on the right. */
    SetBkMode(hdc,TRANSPARENT);
    SetTextColor(hdc,IsWindowEnabled(h)?g_th.editInk:g_th.muted);
    HFONT oldF=(HFONT)SelectObject(hdc,g_font);
    RECT tr=rc; tr.left+=8; tr.right-=28;
    DrawTextW(hdc,txt,-1,&tr,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
    SelectObject(hdc,oldF);
    RECT br={rc.right-26,rc.top,rc.right,rc.bottom};
    DrawDarkChevron(hdc,br,IsWindowEnabled(h)?g_th.muted:g_th.line2);
}
static LRESULT CALLBACK ComboDarkSubclass(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR ref){
    (void)id; (void)ref;
    if(g_dark){
        if(msg==WM_PAINT){
            PAINTSTRUCT ps; HDC hdc=BeginPaint(h,&ps);
            wchar_t txt[512]; txt[0]=0;
            int sel=(int)SendMessageW(h,CB_GETCURSEL,0,0);
            if(sel>=0) SendMessageW(h,CB_GETLBTEXT,sel,(LPARAM)txt);
            PaintDarkFace(h,hdc,txt);
            EndPaint(h,&ps);
            return 0;
        }
        if(msg==WM_ERASEBKGND) return 1;
        if(msg==WM_SETFOCUS || msg==WM_KILLFOCUS) InvalidateRect(h,NULL,TRUE);
    }
    return DefSubclassProc(h,msg,wp,lp);
}
static LRESULT CALLBACK DtpDarkSubclass(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR ref){
    (void)id; (void)ref;
    if(g_dark){
        if(msg==WM_PAINT){
            PAINTSTRUCT ps; HDC hdc=BeginPaint(h,&ps);
            wchar_t buf[64]; buf[0]=0;
            SYSTEMTIME st;
            if(SendMessageW(h,DTM_GETSYSTEMTIME,0,(LPARAM)&st)==GDT_VALID)
                GetDateFormatW(LOCALE_USER_DEFAULT,DATE_SHORTDATE,&st,NULL,buf,64);
            PaintDarkFace(h,hdc,buf);
            EndPaint(h,&ps);
            return 0;
        }
        if(msg==WM_ERASEBKGND) return 1;
        if(msg==WM_SETFOCUS || msg==WM_KILLFOCUS) InvalidateRect(h,NULL,TRUE);
    }
    return DefSubclassProc(h,msg,wp,lp);
}
static LRESULT CALLBACK GroupDarkSubclass(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR ref){
    (void)id; (void)ref;
    if(g_dark && msg==WM_PAINT){
        PAINTSTRUCT ps; HDC hdc=BeginPaint(h,&ps);
        RECT rc; GetClientRect(h,&rc);
        HBRUSH bg=CreateSolidBrush(g_th.card);
        FillRect(hdc,&rc,bg); DeleteObject(bg);
        HPEN pen=CreatePen(PS_SOLID,1,g_th.line2);
        HBRUSH oldBr=(HBRUSH)SelectObject(hdc,GetStockObject(NULL_BRUSH));
        HPEN oldPen=(HPEN)SelectObject(hdc,pen);
        Rectangle(hdc,rc.left,rc.top,rc.right-1,rc.bottom-1);
        SelectObject(hdc,oldBr); SelectObject(hdc,oldPen); DeleteObject(pen);
        /* Title fully inside the box (never straddling the border, so it
           cannot clip), bold, theme ink. */
        wchar_t txt[64]; GetWindowTextW(h,txt,64);
        SetBkMode(hdc,TRANSPARENT);
        SetTextColor(hdc,g_th.ink);
        HFONT oldF=(HFONT)SelectObject(hdc,g_fontBold);
        RECT tr={rc.left+12,rc.top+5,rc.right-12,rc.top+26};
        DrawTextW(hdc,txt,-1,&tr,DT_LEFT|DT_TOP|DT_SINGLELINE|DT_END_ELLIPSIS);
        SelectObject(hdc,oldF);
        EndPaint(h,&ps);
        return 0;
    }
    if(g_dark && msg==WM_ERASEBKGND) return 1;
    return DefSubclassProc(h,msg,wp,lp);
}


/* ---------- v1.13: multi-select camera popup ----------
   The Camera control is a button in the same spot as the old dropdown.
   Clicking it opens a small popup with checkboxes: "All camera models"
   plus one per make (Canon, Nikon, Apple, Sony, Fujifilm, Panasonic).
   The popup hides when it loses focus or Escape is pressed. The button
   text shows the selection ("All camera models" or "Canon, Apple"). */
static void UpdateCamButton(void){
    if(!g_hCamera) return;
    wchar_t txt[256];
    if(g_camMask==0x3F){ wcscpy(txt,L"All camera models"); }
    else if(g_camMask==0){ wcscpy(txt,L"No camera selected"); }
    else {
        txt[0]=0; int first=1;
        for(int i=0;i<N_CAM;i++) if(g_camMask & (1<<i)){
            if(!first) wcscat(txt,L", ");
            wcscat(txt,CAM_MAKES[i]); first=0;
        }
    }
    SetWindowTextW(g_hCamera,txt);
}
static void SyncCamPopup(void){
    if(!g_hCamPopup) return;
    for(int i=0;i<7;i++){
        int checked = (i==0) ? (g_camMask==0x3F) : ((g_camMask & (1<<(i-1)))!=0);
        SendMessageW(g_hCamChk[i],BM_SETCHECK,checked?BST_CHECKED:BST_UNCHECKED,0);
    }
}
static LRESULT CALLBACK CamPopupProc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CTLCOLORSTATIC: case WM_CTLCOLORBTN: {
        HDC hdc=(HDC)wp; SetTextColor(hdc,g_th.ink); SetBkColor(hdc,g_th.card);
        return (LRESULT)g_cardBrush;
    }
    case WM_COMMAND: {
        int id=LOWORD(wp);
        if(id>=ID_CAM_CHK_BASE && id<ID_CAM_CHK_BASE+7){
            int i=id-ID_CAM_CHK_BASE;
            int checked=IsDlgButtonChecked(h,id)==BST_CHECKED;
            if(i==0){
                g_camMask=checked?0x3F:0;
            } else {
                if(checked) g_camMask |= (1<<(i-1));
                else g_camMask &= ~(1<<(i-1));
            }
            SyncCamPopup();
            UpdateCamButton();
            RebuildView();
        }
        return 0;
    }
    case WM_ACTIVATE:
        if(LOWORD(wp)==WA_INACTIVE) ShowWindow(h,SW_HIDE);
        return 0;
    case WM_KEYDOWN:
        if(wp==VK_ESCAPE) ShowWindow(h,SW_HIDE);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC hdc=BeginPaint(h,&ps);
        RECT rc; GetClientRect(h,&rc);
        FillRect(hdc,&rc,g_cardBrush);
        EndPaint(h,&ps);
        return 0;
    }
    }
    return DefWindowProcW(h,msg,wp,lp);
}
static void ToggleCamPopup(void){
    if(g_hCamPopup && IsWindowVisible(g_hCamPopup)){ ShowWindow(g_hCamPopup,SW_HIDE); return; }
    if(!g_hCamPopup){
        WNDCLASSEXW wc; memset(&wc,0,sizeof(wc));
        wc.cbSize=sizeof(wc); wc.lpfnWndProc=CamPopupProc; wc.hInstance=g_hInst;
        wc.lpszClassName=L"MomentCamPopup"; wc.hbrBackground=g_cardBrush;
        wc.hCursor=LoadCursor(NULL,IDC_ARROW);
        RegisterClassExW(&wc);
        g_hCamPopup=CreateWindowExW(WS_EX_TOOLWINDOW,L"MomentCamPopup",L"",
            WS_POPUP|WS_BORDER|WS_CLIPSIBLINGS,0,0,232,184,g_hwnd,NULL,g_hInst,NULL);
        if(!g_hCamPopup) return;
        const wchar_t *labels[7]={L"All camera models",L"Canon",L"Nikon",L"Apple",L"Sony",L"Fujifilm",L"Panasonic"};
        for(int i=0;i<7;i++){
            g_hCamChk[i]=CreateWindowExW(0,L"BUTTON",labels[i],WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_AUTOCHECKBOX,
                10,8+i*24,212,22,g_hCamPopup,(HMENU)(INT_PTR)(ID_CAM_CHK_BASE+i),g_hInst,0);
            SendMessageW(g_hCamChk[i],WM_SETFONT,(WPARAM)g_fontSmall,1);
        }
    }
    SyncCamPopup();
    RECT br; GetWindowRect(g_hCamera,&br);
    int scrH=GetSystemMetrics(SM_CYSCREEN);
    int px=br.left, py=br.bottom+2;
    if(py+184>scrH) py=br.top-184-2;
    SetWindowPos(g_hCamPopup,HWND_TOP,px,py,232,184,SWP_SHOWWINDOW);
    SetForegroundWindow(g_hCamPopup);
}


/* ---------- layout: uniform padding, reflow on resize ---------- */
static HWND g_hTabAll, g_hTabWith, g_hTabWithout, g_hGrpImg, g_hGrpVid;
static int g_scrollY=0, g_contentH=0;   /* vertical scroll: content taller than window */
static void LayoutControls(void){
    if(!g_hwnd) return;
    RECT rc; GetClientRect(g_hwnd,&rc);
    int clientW=rc.right; if(clientW<900) clientW=900;
    int CW=clientW-48;                 /* content width, 24px margins (preview: 20px) */
    int CH=rc.bottom;
    int M=24, GAP=14, SGAP=8;          /* preview: 14px vertical gap between cards */
    int IX=M+8, IW=CW-16;              /* inner content inside cards (16px card padding) */
    int wide=(CW>=920);                /* two-column layout; below this, stack (preview <720px) */
    #define POS(h,xx,yy,ww,hh) MoveWindow((h),(xx),(yy)-g_scrollY,(ww),(hh),TRUE)
    /* header (preview: 44px title bar, logo + title left, theme/about right) */
    POS(g_hLogo,M,12,32,32);
    POS(g_hTitle,64,10,420,32);
    POS(g_hTheme,M+CW-110,14,110,28);
    POS(GetDlgItem(g_hwnd,ID_ABOUT),M+CW-110-SGAP-80,14,80,28);
    POS(g_hTagline,M,50,CW,18);
    int y=74;
    int nCards=0;
    int cardTop=0;
    #define CARD_START() cardTop=y-8
    #define CARD_END() do{ if(nCards<8) g_cards[nCards++]=(RECT){M-8,cardTop,M+CW+8,y+6}; }while(0)
    /* 1. Source folder */
    CARD_START();
    POS(GetDlgItem(g_hwnd,400),IX,y,260,20); y+=22;
    POS(g_hSrc,IX,y,IW-128,38); POS(GetDlgItem(g_hwnd,ID_SRC_BROWSE),IX+IW-120,y,120,38); y+=38+8;
    POS(GetDlgItem(g_hwnd,ID_SUBFOLDERS),IX,y,190,20);
    POS(GetDlgItem(g_hwnd,401),IX+198,y,IW-198,20); y+=20;
    CARD_END(); y+=GAP;
    /* 2. Destination folder */
    CARD_START();
    POS(GetDlgItem(g_hwnd,402),IX,y,260,20); y+=22;
    POS(g_hDst,IX,y,IW-246,38);
    POS(GetDlgItem(g_hwnd,ID_DST_BROWSE),IX+IW-238,y,120,38);
    POS(GetDlgItem(g_hwnd,ID_DST_OPEN),IX+IW-110,y,110,38); y+=38;
    CARD_END(); y+=GAP;
    /* 3. Folder structure + Preview */
    CARD_START();
    if(wide){
        int split=IX+(IW*46)/100;
        POS(GetDlgItem(g_hwnd,403),IX,y,260,20); POS(GetDlgItem(g_hwnd,404),split+12,y,200,20); y+=22;
        POS(g_hStruct,IX,y,split-IX,38);
        POS(g_hPreview,split+12,y,IX+IW-(split+12),38); y+=38;
    } else {
        POS(GetDlgItem(g_hwnd,403),IX,y,260,20); y+=22;
        POS(g_hStruct,IX,y,IW,38); y+=38+8;
        POS(GetDlgItem(g_hwnd,404),IX,y,200,20); y+=22;
        POS(g_hPreview,IX,y,IW,38); y+=38;
    }
    CARD_END(); y+=GAP;
    /* "Use month as name" checkbox, directly below Folder Structure.
       Checked = January/February/...  Unchecked = 01/02/03/...  Default checked. */
    POS(g_hMonthFmt,IX,y+2,220,20); y+=20+GAP;
    /* 4. Duplicate files + Files without EXIF date */
    CARD_START();
    int noexifRow = (g_hNoExif && SendMessageW(g_hNoExif,CB_GETCURSEL,0,0)==3);
    if(wide){
        int colW=(IW-GAP)/2;
        POS(GetDlgItem(g_hwnd,405),IX,y,260,20); POS(GetDlgItem(g_hwnd,406),IX+colW+GAP,y,300,20); y+=22;
        POS(g_hDup,IX,y,colW,38);
        POS(g_hNoExif,IX+colW+GAP,y,colW,38); y+=38;
        if(noexifRow){
            y+=8;
            POS(GetDlgItem(g_hwnd,407),IX+colW+GAP,y,70,20);
            POS(g_hNoExifEdit,IX+colW+GAP+78,y,colW-78-118,28);
            POS(g_hNoExifBrowse,IX+IW-110,y,110,28); y+=28;
        }
    } else {
        POS(GetDlgItem(g_hwnd,405),IX,y,260,20); y+=22;
        POS(g_hDup,IX,y,IW,38); y+=38+8;
        POS(GetDlgItem(g_hwnd,406),IX,y,300,20); y+=22;
        POS(g_hNoExif,IX,y,IW,38); y+=38;
        if(noexifRow){
            y+=8;
            POS(GetDlgItem(g_hwnd,407),IX,y,70,20);
            POS(g_hNoExifEdit,IX+78,y,IW-78-118,28);
            POS(g_hNoExifBrowse,IX+IW-110,y,110,28); y+=28;
        }
    }
    ShowWindow(g_hNoExifEdit,noexifRow?SW_SHOW:SW_HIDE);
    ShowWindow(g_hNoExifBrowse,noexifRow?SW_SHOW:SW_HIDE);
    ShowWindow(GetDlgItem(g_hwnd,407),noexifRow?SW_SHOW:SW_HIDE);
    CARD_END(); y+=GAP;
    /* 5. File types + Camera model (preview: checkboxes in a wrapping row) */
    CARD_START();
    POS(GetDlgItem(g_hwnd,408),IX,y+8,200,20);
    POS(GetDlgItem(g_hwnd,409),IX+IW-340,y+8,100,20);
    POS(g_hCamera,IX+IW-232,y,232,38); y+=44;
    int grpW = wide ? (IW-GAP)/2 : IW;
    int grpX2 = wide ? IX+grpW+GAP : IX;
    int cols = (grpW>=520)?6:((grpW>=380)?5:4);
    int cbW = (grpW-24)/cols;
    int imgRows = (N_IMG+1+cols-1)/cols;   /* +1 = "All files" checkbox in the same grid */
    int vidRows = (N_VID+cols-1)/cols;
    int imgH = 28+imgRows*22+8, vidH = 28+vidRows*22+8;
    int ftH = imgH>vidH?imgH:vidH;
    POS(g_hGrpImg,IX,y,grpW,ftH);
    POS(g_hGrpVid,grpX2,y,grpW,ftH);
    for(int i=0;i<N_IMG;i++){ int r=i/cols,c=i%cols; POS(g_hFtImg[i],IX+12+c*cbW,y+26+r*22,cbW-4,20); }
    { int i=N_IMG; int r=i/cols,c=i%cols; POS(g_hFtAllFiles,IX+12+c*cbW,y+26+r*22,cbW-4,20); }
    POS(GetDlgItem(g_hwnd,ID_FT_IMG_ALL),IX+grpW-216,y+4,104,20);
    POS(GetDlgItem(g_hwnd,ID_FT_IMG_NONE),IX+grpW-104,y+4,96,20);
    for(int i=0;i<N_VID;i++){ int r=i/cols,c=i%cols; POS(g_hFtVid[i],grpX2+12+c*cbW,y+26+r*22,cbW-4,20); }
    POS(GetDlgItem(g_hwnd,ID_FT_VID_ALL),grpX2+grpW-216,y+4,104,20);
    POS(GetDlgItem(g_hwnd,ID_FT_VID_NONE),grpX2+grpW-104,y+4,96,20);
    y+=ftH+6;
    CARD_END(); y+=GAP;
    /* Date range filter only (the Month format combo is gone; the
       "Use month as name" checkbox sits below Folder Structure). */
    POS(GetDlgItem(g_hwnd,ID_RANGE_CHK),IX,y+4,170,20);
    POS(g_hFrom,IX+180,y,120,28);
    POS(GetDlgItem(g_hwnd,411),IX+306,y+4,24,20);
    POS(g_hTo,IX+336,y,120,28);
    POS(GetDlgItem(g_hwnd,412),IX+466,y+4,120,20); y+=36;
    /* FIND FILES (preview: 42px solid accent button) */
    POS(g_hFind,M,y,CW,42); y+=42+14;
    /* filter tabs + counts + Export CSV */
    POS(g_hTabAll,M,y,100,28);
    POS(g_hTabWith,M+108,y,140,28);
    POS(g_hTabWithout,M+256,y,160,28);
    POS(g_hExport,M+CW-130,y,130,28);
    POS(g_hCount,M+424,y,CW-424-138,20); y+=28+8;
    /* file list (flexible height - this is what grows/shrinks with the window) */
    CARD_START();
    int listY=y;
    int bottomBlock=14+56+14+28+6+22+8+18+4+18+8+56+8+18+10;
    int listH=CH-listY-bottomBlock; if(listH<40) listH=40;
    POS(g_hList,IX,listY,IW,listH);
    y=listY+listH+6;
    CARD_END(); y+=GAP;
    /* COPY / MOVE (preview: 56px, equal width, 12px gap) */
    int half=(CW-GAP)/2;
    POS(g_hCopy,M,y,half,56);
    POS(g_hMove,M+half+GAP,y,half,56); y+=56+8;
    /* Safety note, directly under COPY / MOVE (v1.11, replaces the
       removed v1.9 checkbox - same row, same height, no extra control).
       The app does not delete files; the user deletes manually.
       v1.13: the UNDO LAST COPY/MOVE button shares this row, on the
       right. It is hidden until a COPY/MOVE batch finishes, and hides
       again after FIND or after Undo - like the reference app. */
    POS(g_hSafetyNote,M,y+4,CW-240,20);
    POS(g_hUndo,M+CW-232,y,232,28); y+=28+6;
    /* progress + Cancel */
    POS(g_hProgress,M,y+3,CW-140,22);
    POS(g_hCancel,M+CW-130,y,130,28); y+=28+8;
    POS(g_hStatus,M,y,CW,18); y+=18+4;
    POS(g_hWorkLabel,M,y,CW,18); y+=18+8;
    POS(g_hLog,M,y,CW,56); y+=56+8;
    POS(g_hFooter,M,y,CW,18);
    /* list columns: proportional widths, Destination stretches (preview grid) */
    if(g_hList){
        int c0=CW*20/100; if(c0<140) c0=140;
        int c1=CW*16/100; if(c1<130) c1=130;
        int c2=CW*14/100; if(c2<110) c2=110;
        int c4=CW*10/100; if(c4<80) c4=80;
        int dw=CW-c0-c1-c2-c4-24; if(dw<120) dw=120;
        ListView_SetColumnWidth(g_hList,0,c0);
        ListView_SetColumnWidth(g_hList,1,c1);
        ListView_SetColumnWidth(g_hList,2,c2);
        ListView_SetColumnWidth(g_hList,4,c4);
        ListView_SetColumnWidth(g_hList,3,dw);
    }
    g_nCards=nCards;
    /* total content height (footer + bottom margin); if the window is
       shorter, a vertical scrollbar appears and POS() shifts everything. */
    g_contentH=y+18+12;
    {
        int maxScroll=g_contentH-CH; if(maxScroll<0) maxScroll=0;
        if(g_scrollY>maxScroll){ g_scrollY=maxScroll; LayoutControls(); return; }
        SCROLLINFO si; memset(&si,0,sizeof(si)); si.cbSize=sizeof(si);
        si.fMask=SIF_RANGE|SIF_PAGE|SIF_POS; si.nMin=0; si.nMax=g_contentH;
        si.nPage=CH; si.nPos=g_scrollY; SetScrollInfo(g_hwnd,SB_VERT,&si,TRUE);
    }
    #undef POS
    #undef CARD_START
    #undef CARD_END
}

/* ---------- kindness message (shown on first run + in About) ---------- */
static const wchar_t *KINDNESS_MSG =
    L"This app is free, and I ask for nothing in return. But if you have the ability, please help someone else in my name - "
    L"feed a hungry soul, support a needy family, or donate to your local mosque. "
    L"That would be the greatest reward for me. Peace!"
    L"\n\n- Abu Yousuf Pranto";

/* ---------- window procedure ---------- */
static LRESULT CALLBACK WndProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CTLCOLORSTATIC: {
        HDC hdc=(HDC)wp;
        SetTextColor(hdc,g_th.ink);
        HBRUSH br=BrushForControl((HWND)lp);
        SetBkColor(hdc, br==g_cardBrush ? g_th.card : g_th.win);
        return (LRESULT)br;
    }
    case WM_CTLCOLORBTN: {
        HDC hdc=(HDC)wp; SetTextColor(hdc,g_th.ink);
        HBRUSH br=BrushForControl((HWND)lp);
        SetBkColor(hdc, br==g_cardBrush ? g_th.card : g_th.win);
        return (LRESULT)br;
    }
    case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX: {
        HDC hdc=(HDC)wp; SetTextColor(hdc,g_th.editInk); SetBkColor(hdc,g_th.editBg);
        return (LRESULT)g_panelBrush;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC hdc=BeginPaint(hwnd,&ps);
        RECT rc; GetClientRect(hwnd,&rc);
        FillRect(hdc,&rc,g_bgBrush);
        HBRUSH br=CreateSolidBrush(g_th.card);
        HPEN pen=CreatePen(PS_SOLID,1,g_th.line);
        HBRUSH oldBr=(HBRUSH)SelectObject(hdc,br);
        HPEN oldPen=(HPEN)SelectObject(hdc,pen);
        for(int i=0;i<g_nCards;i++){ RECT cr=g_cards[i]; cr.top-=g_scrollY; cr.bottom-=g_scrollY; RoundRect(hdc,cr.left,cr.top,cr.right,cr.bottom,8,8); }
        SelectObject(hdc,oldBr); SelectObject(hdc,oldPen);
        DeleteObject(br); DeleteObject(pen);
        EndPaint(hwnd,&ps); return 0;
    }
    case WM_DRAWITEM: {
        LPDRAWITEMSTRUCT d=(LPDRAWITEMSTRUCT)lp;
        if(d->CtlID==ID_FIND) DrawOwnerButton(d,0);
        else if(d->CtlID==ID_COPY) DrawOwnerButton(d,1);
        else if(d->CtlID==ID_MOVE) DrawOwnerButton(d,2);
        else DrawOwnerButton(d,3);
        return TRUE;
    }
    case WM_VSCROLL:{
        RECT crc; GetClientRect(hwnd,&crc);
        int mx=g_contentH-crc.bottom; if(mx<0) mx=0;
        int ny=g_scrollY;
        switch(LOWORD(wp)){
            case SB_LINEUP: ny-=22; break;
            case SB_LINEDOWN: ny+=22; break;
            case SB_PAGEUP: ny-=200; break;
            case SB_PAGEDOWN: ny+=200; break;
            case SB_THUMBTRACK: case SB_THUMBPOSITION: ny=HIWORD(wp); break;
            default: return 0;
        }
        if(ny<0) ny=0; if(ny>mx) ny=mx;
        if(ny!=g_scrollY){ g_scrollY=ny; LayoutControls(); InvalidateRect(hwnd,NULL,TRUE); }
        return 0;
    }
    case WM_MOUSEWHEEL:{
        RECT crc; GetClientRect(hwnd,&crc);
        int mx=g_contentH-crc.bottom; if(mx<0) mx=0;
        int ny=g_scrollY-(GET_WHEEL_DELTA_WPARAM(wp)/120)*66;
        if(ny<0) ny=0; if(ny>mx) ny=mx;
        if(ny!=g_scrollY){ g_scrollY=ny; LayoutControls(); InvalidateRect(hwnd,NULL,TRUE); }
        return 0;
    }
    case WM_SIZE:
        LayoutControls();
        InvalidateRect(hwnd,NULL,TRUE);
        return 0;
    case WM_GETMINMAXINFO: {
        LPMINMAXINFO mm=(LPMINMAXINFO)lp;
        mm->ptMinTrackSize.x=900; mm->ptMinTrackSize.y=700;
        return 0;
    }
    case WM_TIMER:
        if(wp==ID_TIMER_PROG){ UpdateProgressUI(); }
        return 0;
    case WM_APP_WORKDONE:
        OnWorkDone();
        return 0;
    case WM_NOTIFY: {
        LPNMHDR nm=(LPNMHDR)lp;
        if(nm->hwndFrom==g_hList){
            if(nm->code==LVN_GETDISPINFO){
                NMLVDISPINFO *di=(NMLVDISPINFO*)lp;
                int vi=di->item.iItem;
                if(vi>=0 && vi<g_viewCount && (di->item.mask & LVIF_TEXT)){
                    FileItem *it=&g_items[g_viewIdx[vi]];
                    switch(di->item.iSubItem){
                        case 0: wcsncpy(di->item.pszText,it->name,di->item.cchTextMax); break;
                        case 1: wcsncpy(di->item.pszText,it->hasExif?it->dateStr:L" -  no EXIF  - ",di->item.cchTextMax); break;
                        case 2: wcsncpy(di->item.pszText,it->camera,di->item.cchTextMax); break;
                        case 3: { wchar_t rel[1100], abs[1200];
                                  if(build_dest(it,rel,1100,abs,1200)) wcsncpy(di->item.pszText,abs,di->item.cchTextMax);
                                  else wcsncpy(di->item.pszText,L"(skipped)",di->item.cchTextMax);
                                  break; }
                        case 4: wcsncpy(di->item.pszText,it->hasExif?L"OK":L"No EXIF",di->item.cchTextMax); break;
                    }
                    di->item.pszText[di->item.cchTextMax-1]=0;
                }
                return 0;
            }
            if(nm->code==LVN_COLUMNCLICK){
                LPNMLISTVIEW lv=(LPNMLISTVIEW)lp;
                SortList(lv->iSubItem);
                return 0;
            }
            if(nm->code==NM_DBLCLK || nm->code==LVN_ITEMACTIVATE){
                OpenSelected();
                return 0;
            }
            if(nm->code==NM_CUSTOMDRAW){
                LPNMLVCUSTOMDRAW cd=(LPNMLVCUSTOMDRAW)lp;
                if(cd->nmcd.dwDrawStage==CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
                if(cd->nmcd.dwDrawStage==CDDS_ITEMPREPAINT){
                    cd->clrText=g_th.ink;
                    cd->clrTextBk=(cd->nmcd.dwItemSpec%2)?g_th.editBg:g_th.listAlt;
                    return CDRF_NEWFONT;
                }
            }
        }
        return 0;
    }
    case WM_COMMAND: {
        int id=LOWORD(wp);
        if(id>=ID_FT_IMG_BASE && id<ID_FT_IMG_BASE+N_IMG){
            int i=id-ID_FT_IMG_BASE;
            g_ftImg[i]=IsDlgButtonChecked(hwnd,id)==BST_CHECKED;
            return 0;
        }
        if(id>=ID_FT_VID_BASE && id<ID_FT_VID_BASE+N_VID){
            int i=id-ID_FT_VID_BASE;
            g_ftVid[i]=IsDlgButtonChecked(hwnd,id)==BST_CHECKED;
            return 0;
        }
        if(id==ID_FT_ALLFILES){ g_ftAllFiles=IsDlgButtonChecked(hwnd,id)==BST_CHECKED; return 0; }
        if(id==ID_FT_IMG_ALL){ for(int i=0;i<N_IMG;i++){ g_ftImg[i]=1; SendMessageW(g_hFtImg[i],BM_SETCHECK,BST_CHECKED,0);} return 0; }
        if(id==ID_FT_IMG_NONE){ for(int i=0;i<N_IMG;i++){ g_ftImg[i]=0; SendMessageW(g_hFtImg[i],BM_SETCHECK,0,0);} return 0; }
        if(id==ID_FT_VID_ALL){ for(int i=0;i<N_VID;i++){ g_ftVid[i]=1; SendMessageW(g_hFtVid[i],BM_SETCHECK,BST_CHECKED,0);} return 0; }
        if(id==ID_FT_VID_NONE){ for(int i=0;i<N_VID;i++){ g_ftVid[i]=0; SendMessageW(g_hFtVid[i],BM_SETCHECK,0,0);} return 0; }
        if(id==ID_SRC_BROWSE) browse_folder(g_hSrc);
        else if(id==ID_DST_BROWSE) browse_folder(g_hDst);
        else if(id==ID_NOEXIF_BROWSE){ wchar_t p[1024]=L""; if(pick_folder_w(g_hwnd,p,1024)){ SetWindowTextW(g_hNoExifEdit,p); LoadOptionsFromUI(); } }
        else if(id==ID_DST_OPEN){ wchar_t d[1024]; GetWindowTextW(g_hDst,d,1024); if(d[0]) ShellExecuteW(NULL,L"open",d,NULL,NULL,SW_SHOW); }
        else if(id==ID_FIND) StartScan();
        else if(id==ID_COPY) StartProcess(0);
        else if(id==ID_UNDO) StartUndo();
        else if(id==ID_CAMERA) ToggleCamPopup();
        else if(id==ID_MOVE){
            if(MessageBoxW(hwnd,L"MOVE will move the files out of the Source folder directly (like Windows Explorer).\nContinue?",APP_NAME,MB_YESNO|MB_ICONQUESTION)==IDYES) StartProcess(1); }
        else if(id==ID_CANCEL){ InterlockedExchange(&g_cancel,1); SetWindowTextW(g_hWorkLabel,L"Cancelling... please wait."); EnableWindow(g_hCancel,FALSE); }
        else if(id==ID_EXPORT) ExportCSV();
        else if(id==ID_ABOUT){
            wchar_t about[2000];
            swprintf(about,1999,
                L"Moment Organizer v1.13\n"
                L"Sort photos and videos by the moment they were taken.\n\n"
                L"by Abu Yousuf Pranto\n\n"
                L"Fast, offline, no install. Sorts by EXIF Date Taken,\n"
                L"with video date support, duplicate handling and\n"
                L"a headless command-line mode for batch jobs.\n\n"
                L"Undo Last Copy/Move reverses only the last batch in\n"
                L"this session. It never restores a file that was\n"
                L"overwritten in Overwrite mode.\n\n%ls\n\n"
                L"Disclaimer: This software is provided AS IS, with no\n"
                L"warranty of any kind. The author is not liable for any\n"
                L"loss or damage, including lost or deleted photos or\n"
                L"videos. MOVE moves the original files out of the source\n"
                L"folder directly (like Windows Explorer). This app does\n"
                L"not delete files. For safety, use COPY first, then\n"
                L"delete the originals yourself if you want. Always back\n"
                L"up your files first, and test COPY on a small folder\n"
                L"before using MOVE. Use at your own risk.",
                KINDNESS_MSG);
            MessageBoxW(hwnd,about,APP_NAME, MB_ICONINFORMATION|MB_OK);
        }
        else if(id==ID_TAB_ALL){ g_filter=0; RebuildView(); }
        else if(id==ID_TAB_WITH){ g_filter=1; RebuildView(); }
        else if(id==ID_TAB_WITHOUT){ g_filter=2; RebuildView(); }
        else if(id==ID_THEME){ g_dark=!g_dark; SaveTheme(); ApplyTheme(); }
        else if(id==ID_MONTHFMT){ LoadOptionsFromUI(); RebuildStructCombo(); UpdatePreview(); RebuildView(); }
        else if(id==ID_RANGE_CHK){ BOOL on=IsDlgButtonChecked(g_hwnd,ID_RANGE_CHK)==BST_CHECKED; EnableWindow(g_hFrom,on); EnableWindow(g_hTo,on); }
        else if(id==ID_STRUCT||id==ID_DUP){ if(HIWORD(wp)==CBN_SELCHANGE){ LoadOptionsFromUI(); UpdatePreview(); RebuildView(); } }
        else if(id==ID_NOEXIF){ if(HIWORD(wp)==CBN_SELCHANGE){ LoadOptionsFromUI(); UpdatePreview(); LayoutControls(); RebuildView(); } }
        return 0;
    }
    case WM_DESTROY:
        if(g_hThread){ InterlockedExchange(&g_cancel,1); WaitForSingleObject(g_hThread,2000); }
        PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

/* ---------- labels with ids (so LayoutControls can move them) ---------- */
static HWND mk_label_id(int x,int y,int w,int h,const wchar_t*txt,int id){
    HWND c=CreateWindowExW(0,L"STATIC",txt,WS_CHILD|WS_VISIBLE,x,y,w,h,g_hwnd,(HMENU)(INT_PTR)id,g_hInst,0);
    SendMessageW(c,WM_SETFONT,(WPARAM)g_fontSmallBold,1); return c;
}

/* ---------- CLI ---------- */
static void CliPrint(const wchar_t *s){
    HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
    if(h==INVALID_HANDLE_VALUE) return;
    DWORD mode=0;
    if(GetConsoleMode(h,&mode)){ DWORD w=0; WriteConsoleW(h,s,(DWORD)wcslen(s),&w,NULL); }
    else { char u8[4200]; int n=w2u(s,u8,sizeof(u8)); if(n>1){ DWORD w=0; WriteFile(h,u8,(DWORD)n-1,&w,NULL); } }
}
static void CliUsage(void){
    CliPrint(
        L"Moment Organizer v1.13  -  by Abu Yousuf Pranto\r\n"
        L"Usage (headless batch mode):\r\n"
        L"  MomentOrganizer.exe /copy /source:\"C:\\Photos\" /dest:\"D:\\Sorted\"\r\n"
        L"  MomentOrganizer.exe /move /source:\"C:\\Photos\" /dest:\"D:\\Sorted\" /structure:0 /subfolders:yes\r\n"
        L"Options:\r\n"
        L"  /copy | /move            copy (keep originals) or move (direct move, like Windows Explorer)\r\n"
        L"  /safemove:yes|no        accepted but ignored - MOVE is always a direct move\r\n"
        L"  /source:\"path\"          folder to scan (required)\r\n"
        L"  /dest:\"path\"            destination folder (required)\r\n"
        L"  /structure:n|name       0=Year/Month/Date, 1=Year/Month, 2=Year/Month/Date/Camera,\r\n"
        L"                          3=Year, 4=Year-Month-Date, 5=Year/Month/Camera,\r\n"
        L"                          6=Camera/Year/Month/Date, 7=Month only, 8=Date only,\r\n"
        L"                          9=Camera/Year, 10=Camera/Year/Month, 11=Custom template\r\n"
        L"  /template:\"{YYYY}/{Month}/{DD}\"   custom folder template (sets /structure:11)\r\n"
        L"                          tokens: {YYYY} {YY} {MM} {DD} {Month} {Camera} {Sep}\r\n"
        L"  /separator:underscore|dash|none   {Sep} in a custom template (default underscore)\r\n"
        L"  /camera:Canon,Apple|all   only copy/move those makes (comma-separated, default all)\r\n"
        L"  /dupmatch:names|contents   duplicate = same name (default) or same name AND contents\r\n"
        L"  /subfolders:yes|no      include subfolders (default yes)\r\n"
        L"  /monthname:yes|no       month as name (January) or number (01) (default yes)\r\n"
        L"  /dup:rename|skip|overwrite|duplicates   duplicate handling (default rename)\r\n"
        L"  /noexif:nodate|filedate|skip|userfolder   files without EXIF (default nodate -> _NoDate)\r\n"
        L"  /noexiffolder:\"path\"   folder for /noexif:userfolder\r\n"
        L"  /from:YYYY-MM-DD  /to:YYYY-MM-DD   only dates between (Date Taken)\r\n"
        L"  /log:\"path\"             also write progress to this log file\r\n"
        L"Without /copy or /move the graphical window opens instead.\r\n");
}
static int parse_structure(const wchar_t *v){
    wchar_t *end=NULL; long n=wcstol(v,&end,10);
    if(end!=v && end && *end==0 && n>=0 && n<=11) return (int)n;
    wchar_t low[64]; wcsncpy(low,v,63); low[63]=0; lower_w(low);
    for(int i=0;i<N_STRUCT;i++){
        wchar_t sn[64]; wcsncpy(sn,STRUCT_NAMES[i],63); sn[63]=0; lower_w(sn);
        if(!wcscmp(low,sn)) return i;
    }
    for(int i=0;i<N_STRUCT;i++){
        wchar_t sn[64]; wcsncpy(sn,STRUCT_NAMES[i],63); sn[63]=0; lower_w(sn);
        if(wcsncmp(sn,low,wcslen(low))==0) return i;
    }
    return -1;
}
static int RunCli(int argc, wchar_t **argv){
    int isMove=-1;
    wchar_t logPath[1024]=L"";
    memset(&g_opt,0,sizeof(g_opt));
    g_opt.structure=0; g_opt.dup=0; g_opt.noexif=0; g_opt.subfolders=1;
    g_opt.monthName=1; g_opt.rangeOn=0; g_opt.camMask=0x3F;
    for(int i=0;i<N_IMG;i++) g_ftImg[i]=1;
    for(int i=0;i<N_VID;i++) g_ftVid[i]=1;
    g_ftAllFiles=0;
    for(int i=1;i<argc;i++){
        wchar_t *a=argv[i];
        if(a[0]==L'/'||a[0]==L'-') a++;
        wchar_t key[64], val[1024];
        wchar_t *sep=wcschr(a,L':'); if(!sep) sep=wcschr(a,L'=');
        if(sep){ size_t kl=sep-a; if(kl>63) kl=63; wcsncpy(key,a,kl); key[kl]=0; wcsncpy(val,sep+1,1023); val[1023]=0; }
        else { wcsncpy(key,a,63); key[63]=0; val[0]=0; }
        if(!_wcsicmp(key,L"copy")) isMove=0;
        else if(!_wcsicmp(key,L"move")) isMove=1;
        else if(!_wcsicmp(key,L"source")) wcsncpy(g_opt.src,val,1023);
        else if(!_wcsicmp(key,L"dest")) wcsncpy(g_opt.dst,val,1023);
        else if(!_wcsicmp(key,L"structure")){ int s=parse_structure(val); if(s<0){ CliPrint(L"Unknown /structure value.\r\n"); CliUsage(); return 1; } g_opt.structure=s; }
        else if(!_wcsicmp(key,L"subfolders")) g_opt.subfolders=(!_wcsicmp(val,L"yes")||!_wcsicmp(val,L"1")||!_wcsicmp(val,L"true"));
        else if(!_wcsicmp(key,L"monthname")||!_wcsicmp(key,L"month")) g_opt.monthName=(!_wcsicmp(val,L"yes")||!_wcsicmp(val,L"1")||!_wcsicmp(val,L"true")||!_wcsicmp(val,L"name"));
        else if(!_wcsicmp(key,L"dup")){
            if(!_wcsicmp(val,L"rename")) g_opt.dup=0;
            else if(!_wcsicmp(val,L"skip")) g_opt.dup=1;
            else if(!_wcsicmp(val,L"overwrite")) g_opt.dup=2;
            else if(!_wcsicmp(val,L"duplicates")) g_opt.dup=3;
            else { CliPrint(L"Unknown /dup value (rename|skip|overwrite|duplicates).\r\n"); return 1; }
        }
        else if(!_wcsicmp(key,L"noexif")){
            if(!_wcsicmp(val,L"nodate")) g_opt.noexif=0;
            else if(!_wcsicmp(val,L"filedate")) g_opt.noexif=1;
            else if(!_wcsicmp(val,L"skip")) g_opt.noexif=2;
            else if(!_wcsicmp(val,L"userfolder")) g_opt.noexif=3;
            else { CliPrint(L"Unknown /noexif value (nodate|filedate|skip|userfolder).\r\n"); return 1; }
        }
        else if(!_wcsicmp(key,L"noexiffolder")) wcsncpy(g_opt.noexifFolder,val,1023);
        else if(!_wcsicmp(key,L"from")||!_wcsicmp(key,L"to")){
            /* /from:YYYY-MM-DD and /to:YYYY-MM-DD - date-range filter (v1.12:
               the GUI has this filter, the CLI did not). Parsed by hand:
               swscanf would pull MinGW's whole scanf implementation into
               the exe (+30 KB). */
            int y=0,m=0,d=0;
            const wchar_t *p=val;
            if(!(iswdigit(p[0])&&iswdigit(p[1])&&iswdigit(p[2])&&iswdigit(p[3])&&p[4]==L'-'
                 &&iswdigit(p[5])&&iswdigit(p[6])&&p[7]==L'-'
                 &&iswdigit(p[8])&&iswdigit(p[9])&&p[10]==0)){
                CliPrint(L"Bad date - use YYYY-MM-DD.\r\n"); return 1;
            }
            y=(p[0]-L'0')*1000+(p[1]-L'0')*100+(p[2]-L'0')*10+(p[3]-L'0');
            m=(p[5]-L'0')*10+(p[6]-L'0'); d=(p[8]-L'0')*10+(p[9]-L'0');
            if(y<1990 || y>2100 || m<1 || m>12 || d<1 || d>31){
                CliPrint(L"Bad date - use YYYY-MM-DD.\r\n"); return 1;
            }
            g_opt.rangeOn=1;
            if(!_wcsicmp(key,L"from")){ g_opt.from.wYear=(WORD)y; g_opt.from.wMonth=(WORD)m; g_opt.from.wDay=(WORD)d; }
            else { g_opt.to.wYear=(WORD)y; g_opt.to.wMonth=(WORD)m; g_opt.to.wDay=(WORD)d; }
        }
        else if(!_wcsicmp(key,L"camera")){
            /* v1.13: comma-separated makes, e.g. /camera:Canon,Apple.
               "all" (or empty) = every make. */
            if(!_wcsicmp(val,L"all")||!val[0]) g_opt.camMask=0x3F;
            else {
                int mask=0;
                wchar_t buf[256]; wcsncpy(buf,val,255); buf[255]=0;
                /* split on ',' by hand: MinGW's wcstok has no context arg */
                wchar_t *p=buf;
                while(*p){
                    wchar_t *comma=wcschr(p,L',');
                    if(comma) *comma=0;
                    wchar_t *tok=p;
                    while(*tok==L' ') tok++;
                    wchar_t *e=tok+wcslen(tok); while(e>tok && e[-1]==L' ') *--e=0;
                    int bit=-1;
                    for(int i=0;i<N_CAM;i++) if(!_wcsicmp(tok,CAM_MAKES[i])) bit=i;
                    if(bit<0){ CliPrint(L"Unknown /camera value (Canon|Nikon|Apple|Sony|Fujifilm|Panasonic|all, comma-separated).\r\n"); return 1; }
                    mask |= (1<<bit);
                    if(!comma) break;
                    p=comma+1;
                }
                g_opt.camMask=mask;
            }
        }
        else if(!_wcsicmp(key,L"template")){ wcsncpy(g_opt.customTemplate,val,255); g_opt.customTemplate[255]=0; g_opt.structure=11; }
        else if(!_wcsicmp(key,L"separator")){
            if(!_wcsicmp(val,L"underscore")||!_wcsicmp(val,L"_")) g_opt.sepMode=0;
            else if(!_wcsicmp(val,L"dash")||!_wcsicmp(val,L"-")) g_opt.sepMode=1;
            else if(!_wcsicmp(val,L"none")||!_wcsicmp(val,L"")) g_opt.sepMode=2;
            else { CliPrint(L"Unknown /separator value (underscore|dash|none).\r\n"); return 1; }
        }
        else if(!_wcsicmp(key,L"dupmatch")){
            if(!_wcsicmp(val,L"names")) g_opt.dupMatchContents=0;
            else if(!_wcsicmp(val,L"contents")) g_opt.dupMatchContents=1;
            else { CliPrint(L"Unknown /dupmatch value (names|contents).\r\n"); return 1; }
        }
        else if(!_wcsicmp(key,L"safemove")) { /* v1.11: accepted but ignored - MOVE is always a direct move */ }
        else if(!_wcsicmp(key,L"log")) wcsncpy(logPath,val,1023);
        else { CliPrint(L"Unknown option: "); CliPrint(argv[i]); CliPrint(L"\r\n"); CliUsage(); return 1; }
    }
    if(isMove<0){ CliUsage(); return 1; }
    if(!g_opt.src[0]||!g_opt.dst[0]){ CliPrint(L"/source and /dest are required.\r\n"); CliUsage(); return 1; }
    DWORD a=GetFileAttributesW(g_opt.src);
    if(a==INVALID_FILE_ATTRIBUTES||!(a&FILE_ATTRIBUTE_DIRECTORY)){ CliPrint(L"Source folder does not exist.\r\n"); return 1; }
    /* v1.12 FIX: destination pre-flight (same as the GUI): if the
       destination cannot be created or reached, fail now with ONE clear
       message instead of one cryptic error per file. */
    ensure_dir_w(g_opt.dst);
    DWORD da=GetFileAttributesW(g_opt.dst);
    if(da==INVALID_FILE_ATTRIBUTES||!(da&FILE_ATTRIBUTE_DIRECTORY)){
        CliPrint(L"Cannot create or access the Destination folder. Check that the drive is connected and that you have permission to write there.\r\n"); return 1;
    }
    if(g_opt.noexif==3 && g_opt.noexifFolder[0]){
        ensure_dir_w(g_opt.noexifFolder);
        DWORD na=GetFileAttributesW(g_opt.noexifFolder);
        if(na==INVALID_FILE_ATTRIBUTES||!(na&FILE_ATTRIBUTE_DIRECTORY)){
            CliPrint(L"Cannot create or access the No-EXIF folder. Check that the drive is connected and that you have permission to write there.\r\n"); return 1;
        }
    }
    g_cli=1;
    g_camMask=g_opt.camMask;   /* cam_match reads the global mask */
    if(!AttachConsole(ATTACH_PARENT_PROCESS)) AllocConsole();
    g_monthName=g_opt.monthName;   /* CLI must honour /monthname (build_dest reads the global) */
    if(logPath[0]) g_hCliLog=CreateFileW(logPath,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    else {
        wchar_t lp[1200]; swprintf(lp,1199,L"%ls\\MomentOrganizer-log.txt",g_opt.dst);
        g_hCliLog=CreateFileW(lp,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    }
    LogMsg(L"Moment Organizer v1.13  -  by Abu Yousuf Pranto  -  batch mode (%ls)", isMove?L"MOVE":L"COPY");
    if(isMove) LogMsg(L"MOVE: direct move (like Windows Explorer)");
    LogMsg(L"Source: \"%ls\"   Destination: \"%ls\"   Structure: %ls   Subfolders: %ls",
        g_opt.src, g_opt.dst, STRUCT_NAMES[g_opt.structure], g_opt.subfolders?L"yes":L"no");
    DWORD t0=GetTickCount();
    ScanCore();
    LogMsg(L"Scan complete: %d file(s), %d with EXIF date, %d without.",g_count,g_withCount,g_withoutCount);
    if(g_damagedSkipped>0) LogMsg(L"Note: %d file(s) skipped - damaged filenames (see above).", g_damagedSkipped);
    if(g_count==0){ LogMsg(L"Nothing to do."); if(g_hCliLog!=INVALID_HANDLE_VALUE) CloseHandle(g_hCliLog); return 0; }
    g_workStart=t0;
    ProcessCore(isMove);
    wchar_t el[16]; fmt_time(GetTickCount()-t0,el,16);
    LogMsg(L"Done in %ls: %d copied/moved, %d skipped, %d renamed, %d errors.",el,g_ok,g_skipped,g_renamed,g_errors);
    if(g_hCliLog!=INVALID_HANDLE_VALUE) CloseHandle(g_hCliLog);
    return g_errors?2:0;
}

/* ---------- first-run kindness welcome ---------- */
static void ShowKindnessOnce(void){
    HKEY k; DWORD v=0, sz=sizeof(v), type=0;
    int shown=0;
    if(RegOpenKeyExW(HKEY_CURRENT_USER,REG_KEY,0,KEY_READ,&k)==ERROR_SUCCESS){
        if(RegQueryValueExW(k,L"KindnessShown",NULL,&type,(LPBYTE)&v,&sz)==ERROR_SUCCESS && v!=0) shown=1;
        RegCloseKey(k);
    }
    if(shown) return;
    MessageBoxW(g_hwnd,KINDNESS_MSG,L"Moment Organizer  -  Thank you",MB_ICONINFORMATION|MB_OK);
    if(RegCreateKeyExW(HKEY_CURRENT_USER,REG_KEY,0,NULL,0,KEY_WRITE,NULL,&k,NULL)==ERROR_SUCCESS){
        DWORD one=1; RegSetValueExW(k,L"KindnessShown",0,REG_DWORD,(LPBYTE)&one,sizeof(one)); RegCloseKey(k);
    }
}

/* ---------- main window ---------- */
int WINAPI WinMain(HINSTANCE hInst,HINSTANCE hPrev,LPSTR cmd,int show){
    (void)hPrev; (void)cmd; g_hInst=hInst;
    /* CLI / batch mode first: no window at all when /copy or /move is given. */
    {
        int cargc=0; wchar_t **cargv=CommandLineToArgvW(GetCommandLineW(),&cargc);
        int wantCli=0;
        if(cargv){
            for(int i=1;i<cargc;i++){
                wchar_t *a=cargv[i]; if(a[0]==L'/'||a[0]==L'-') a++;
                if(!_wcsicmp(a,L"copy")||!_wcsicmp(a,L"move")){ wantCli=1; break; }
            }
        }
        if(wantCli){
            InitializeCriticalSection(&g_csProg);
            InitializeCriticalSection(&g_csLog);
            int rc=RunCli(cargc,cargv);
            LocalFree(cargv);
            return rc;
        }
        LocalFree(cargv);
    }
    CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
    InitializeCriticalSection(&g_csProg);
    InitializeCriticalSection(&g_csLog);
    INITCOMMONCONTROLSEX icc; icc.dwSize=sizeof(icc); icc.dwICC=ICC_LISTVIEW_CLASSES|ICC_PROGRESS_CLASS|ICC_BAR_CLASSES|ICC_DATE_CLASSES;
    InitCommonControlsEx(&icc);
    LoadTheme(); g_th=CurTheme();
    g_bgBrush=CreateSolidBrush(g_th.win);
    g_panelBrush=CreateSolidBrush(g_th.editBg);
    g_cardBrush=CreateSolidBrush(g_th.card);
    g_font=CreateFontW(-15,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_fontBold=CreateFontW(-16,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_fontTitle=CreateFontW(-22,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_fontMono=CreateFontW(-13,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Consolas");
    g_fontSmall=CreateFontW(-13,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_fontSmallBold=CreateFontW(-13,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_hIconBig=(HICON)LoadImageW(g_hInst,MAKEINTRESOURCEW(1),IMAGE_ICON,32,32,LR_DEFAULTCOLOR);
    g_hIconSmall=(HICON)LoadImageW(g_hInst,MAKEINTRESOURCEW(1),IMAGE_ICON,16,16,LR_DEFAULTCOLOR);
    WNDCLASSEXW wc; memset(&wc,0,sizeof(wc));
    wc.cbSize=sizeof(wc);
    wc.lpfnWndProc=WndProc; wc.hInstance=hInst; wc.lpszClassName=L"MomentOrganizer";
    wc.hbrBackground=g_bgBrush; wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    wc.hIcon=g_hIconBig?g_hIconBig:LoadIcon(NULL,IDI_APPLICATION);
    wc.hIconSm=g_hIconSmall;
    RegisterClassExW(&wc);
    int W=1080,H=1020;
    int scrH=GetSystemMetrics(SM_CYSCREEN); if(H>scrH-60) H=scrH-60; if(H<700) H=700;
    int scrW=GetSystemMetrics(SM_CXSCREEN); if(W>scrW-40) W=scrW-40; if(W<920) W=920;
    int sx=(GetSystemMetrics(SM_CXSCREEN)-W)/2, sy=(GetSystemMetrics(SM_CYSCREEN)-H)/2; if(sy<0) sy=0;
    g_hwnd=CreateWindowExW(0,L"MomentOrganizer",L"Moment Organizer  -  Sort photos and videos by the moment they were taken",
        WS_OVERLAPPEDWINDOW,sx,sy,W,H,NULL,NULL,hInst,NULL);
    if(g_hIconBig){
        SendMessageW(g_hwnd,WM_SETICON,ICON_BIG,(LPARAM)g_hIconBig);
        SendMessageW(g_hwnd,WM_SETICON,ICON_SMALL,(LPARAM)g_hIconSmall);
    }
    /* header */
    g_hLogo=CreateWindowExW(0,L"STATIC",NULL,WS_CHILD|WS_VISIBLE|SS_ICON,0,0,32,32,g_hwnd,(HMENU)(INT_PTR)ID_LOGO,hInst,0);
    if(g_hIconBig) SendMessageW(g_hLogo,STM_SETIMAGE,IMAGE_ICON,(LPARAM)g_hIconBig);
    g_hTitle=CreateWindowExW(0,L"STATIC",L"Moment Organizer",WS_CHILD|WS_VISIBLE,0,0,420,32,g_hwnd,0,hInst,0);
    SendMessageW(g_hTitle,WM_SETFONT,(WPARAM)g_fontTitle,1);
    g_hTheme=mk_button(0,0,0,0,L"Dark mode",ID_THEME);
    mk_button(0,0,0,0,L"About",ID_ABOUT);
    g_hTagline=mk_label(0,0,0,0,L"Sort photos and videos by the moment they were taken");
    /* 1 Source */
    mk_label_id(0,0,0,0,L"1.  Source folder",400);
    g_hSrc=mk_edit(0,0,0,0,ID_SRC_EDIT); mk_button(0,0,0,0,L"Browse...",ID_SRC_BROWSE);
    mk_check(0,0,0,0,L"Include subfolders",ID_SUBFOLDERS,1);
    mk_label_id(0,0,0,0,L"Folder with the photos / videos you want to sort.",401);
    /* 2 Destination */
    mk_label_id(0,0,0,0,L"2.  Destination folder",402);
    g_hDst=mk_edit(0,0,0,0,ID_DST_EDIT); mk_button(0,0,0,0,L"Browse...",ID_DST_BROWSE); mk_button(0,0,0,0,L"Open folder",ID_DST_OPEN);
    /* 3 Folder structure */
    mk_label_id(0,0,0,0,L"3.  Folder structure",403); mk_label_id(0,0,0,0,L"Preview:",404);
    g_hStruct=mk_combo(0,0,0,ID_STRUCT);
    RebuildStructCombo();
    g_hPreview=mk_edit(0,0,0,0,ID_PREVIEW); SendMessageW(g_hPreview,EM_SETREADONLY,TRUE,0);
    /* 4 Duplicate + No-EXIF */
    mk_label_id(0,0,0,0,L"4.  Duplicate files",405); mk_label_id(0,0,0,0,L"5.  Files without EXIF date",406);
    g_hDup=mk_combo(0,0,0,ID_DUP);
    const wchar_t *dups[]={L"Rename  -  add _1, _2, ... (recommended)",L"Skip  -  do not move or copy",L"Overwrite the existing file",L"Move to a Duplicates folder"};
    for(int i=0;i<4;i++) SendMessageW(g_hDup,CB_ADDSTRING,0,(LPARAM)dups[i]);
    SendMessageW(g_hDup,CB_SETCURSEL,0,0);
    g_hNoExif=mk_combo(0,0,0,ID_NOEXIF);
    const wchar_t *noex[]={L"Move to a _NoDate folder (recommended)",L"Use the file date instead",L"Skip  -  do not move or copy",L"Move to a user-defined folder..."};
    for(int i=0;i<4;i++) SendMessageW(g_hNoExif,CB_ADDSTRING,0,(LPARAM)noex[i]);
    SendMessageW(g_hNoExif,CB_SETCURSEL,0,0);
    mk_label_id(0,0,0,0,L"Folder:",407);
    g_hNoExifEdit=mk_edit(0,0,0,0,ID_NOEXIF_EDIT);
    g_hNoExifBrowse=mk_button(0,0,0,0,L"Browse...",ID_NOEXIF_BROWSE);
    /* 5 File types */
    mk_label_id(0,0,0,0,L"6.  File types",408); mk_label_id(0,0,0,0,L"Camera model:",409);
    g_hGrpImg=mk_group(0,0,0,0,L"Images");
    for(int i=0;i<N_IMG;i++){ g_ftImg[i]=1; g_hFtImg[i]=mk_check(0,0,0,0,IMG_LABELS[i],ID_FT_IMG_BASE+i,1); }
    g_hFtAllFiles=mk_check(0,0,0,0,L"All files",ID_FT_ALLFILES,0);
    mk_button(0,0,0,0,L"Check all",ID_FT_IMG_ALL);
    mk_button(0,0,0,0,L"Uncheck all",ID_FT_IMG_NONE);
    g_hGrpVid=mk_group(0,0,0,0,L"Videos");
    for(int i=0;i<N_VID;i++){ g_ftVid[i]=1; g_hFtVid[i]=mk_check(0,0,0,0,VID_LABELS[i],ID_FT_VID_BASE+i,1); }
    mk_button(0,0,0,0,L"Check all",ID_FT_VID_ALL);
    mk_button(0,0,0,0,L"Uncheck all",ID_FT_VID_NONE);
    g_hCamera=mk_button(0,0,0,0,L"All camera models",ID_CAMERA);
    /* Month format + Date range filter */
    mk_label_id(0,0,0,0,L"Month format:",410);
    g_hMonthFmt=mk_check(0,0,0,0,L"Use month as name",ID_MONTHFMT,1);
    mk_check(0,0,0,0,L"Only dates between:",ID_RANGE_CHK,0);
    g_hFrom=CreateWindowExW(0,L"SysDateTimePick32",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|DTS_SHORTDATEFORMAT,0,0,120,24,g_hwnd,(HMENU)(INT_PTR)ID_FROM,hInst,0);
    SendMessageW(g_hFrom,WM_SETFONT,(WPARAM)g_font,1);
    mk_label_id(0,0,0,0,L"to",411);
    g_hTo=CreateWindowExW(0,L"SysDateTimePick32",L"",WS_CHILD|WS_VISIBLE|WS_TABSTOP|DTS_SHORTDATEFORMAT,0,0,120,24,g_hwnd,(HMENU)(INT_PTR)ID_TO,hInst,0);
    SendMessageW(g_hTo,WM_SETFONT,(WPARAM)g_font,1);
    { SYSTEMTIME st; st.wYear=2020; st.wMonth=1; st.wDayOfWeek=0; st.wDay=1; st.wHour=0; st.wMinute=0; st.wSecond=0; st.wMilliseconds=0; SendMessageW(g_hFrom,DTM_SETSYSTEMTIME,GDT_VALID,(LPARAM)&st); st.wYear=2026; st.wMonth=12; st.wDay=31; SendMessageW(g_hTo,DTM_SETSYSTEMTIME,GDT_VALID,(LPARAM)&st); }
    EnableWindow(g_hFrom,FALSE); EnableWindow(g_hTo,FALSE);
    mk_label_id(0,0,0,0,L"(Date Taken)",412);
    /* FIND FILES */
    g_hFind=mk_button(0,0,0,0,L"FIND FILES",ID_FIND);
    /* filter tabs + counts + export */
    g_hTabAll=mk_button(0,0,0,0,L"All files",ID_TAB_ALL);
    g_hTabWith=mk_button(0,0,0,0,L"With EXIF date",ID_TAB_WITH);
    g_hTabWithout=mk_button(0,0,0,0,L"Without EXIF",ID_TAB_WITHOUT);
    g_hExport=mk_button(0,0,0,0,L"Export CSV",ID_EXPORT);
    g_hCount=mk_label(0,0,0,0,L"Found: 0 files  |  With EXIF date: 0  |  Without EXIF: 0");
    SendMessageW(g_hCount,WM_SETFONT,(WPARAM)g_fontSmall,1);
    /* list (virtual: LVS_OWNERDATA, rows supplied on demand) */
    g_hList=CreateWindowExW(0,WC_LISTVIEWW,L"",WS_CHILD|WS_VISIBLE|WS_BORDER|LVS_REPORT|LVS_OWNERDATA|LVS_SINGLESEL|WS_VSCROLL|WS_HSCROLL,0,0,0,0,g_hwnd,(HMENU)(INT_PTR)ID_LIST,hInst,0);
    SendMessageW(g_hList,WM_SETFONT,(WPARAM)g_font,1);
    ListView_SetExtendedListViewStyle(g_hList,LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
    { HIMAGELIST hRowImg=ImageList_Create(1,40,ILC_COLOR32,1,0);
      if(hRowImg) ListView_SetImageList(g_hList,hRowImg,LVSIL_SMALL); }
    SetWindowTheme(g_hList,L"",L"");
    SetWindowTheme(ListView_GetHeader(g_hList),L"",L"");
    SetWindowSubclass(ListView_GetHeader(g_hList),HeaderSubclass,1,0);
    ListView_SetBkColor(g_hList,g_th.editBg);
    ListView_SetTextBkColor(g_hList,g_th.editBg);
    ListView_SetTextColor(g_hList,g_th.ink);
    LVCOLUMNW col; memset(&col,0,sizeof(col)); col.mask=LVCF_TEXT|LVCF_WIDTH;
    const wchar_t *cols[]={L"File",L"Date Taken",L"Camera",L"Destination",L"Status"};
    int widths[]={200,170,150,320,100};
    for(int i=0;i<5;i++){ col.pszText=(LPWSTR)cols[i]; col.cx=widths[i]; ListView_InsertColumn(g_hList,i,&col); }
    /* COPY / MOVE */
    g_hCopy=mk_button(0,0,0,0,L"COPY\nKEEP ORIGINAL FILES",ID_COPY);
    g_hMove=mk_button(0,0,0,0,L"MOVE\nMOVE FILES OUT OF SOURCE FOLDER",ID_MOVE);
    /* v1.13: UNDO LAST COPY/MOVE - hidden until a batch finishes. */
    g_hUndo=mk_button(0,0,0,0,L"UNDO LAST COPY/MOVE",ID_UNDO);
    ShowWindow(g_hUndo,SW_HIDE);
    g_hSafetyNote=mk_label(0,0,0,0,L"For safety, use COPY first, then delete the originals yourself if you want.");
    SendMessageW(g_hSafetyNote,WM_SETFONT,(WPARAM)g_fontSmall,1);
    g_hProgress=CreateWindowExW(0,PROGRESS_CLASSW,L"",WS_CHILD|WS_VISIBLE|PBS_SMOOTH|PBS_MARQUEE,0,0,0,0,g_hwnd,(HMENU)(INT_PTR)ID_PROGRESS,hInst,0);
    SetWindowTheme(g_hProgress,L"",L"");
    SendMessageW(g_hProgress,PBM_SETBARCOLOR,0,RGB(14,165,233));
    SendMessageW(g_hProgress,PBM_SETBKCOLOR,0,g_th.editBg);
    g_hCancel=mk_button(0,0,0,0,L"Cancel",ID_CANCEL);
    EnableWindow(g_hCancel,FALSE);
    g_hStatus=mk_label(0,0,0,0,L"Ready  -  choose Source and Destination, then FIND FILES.");
    g_hWorkLabel=mk_label(0,0,0,0,L"Ready.");
    g_hStatusPath=CreateWindowExW(0,L"STATIC",L"",WS_CHILD|WS_VISIBLE|SS_RIGHT,0,0,0,0,g_hwnd,0,hInst,0);
    SendMessageW(g_hStatusPath,WM_SETFONT,(WPARAM)g_fontMono,1);
    g_hLog=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_VISIBLE|WS_BORDER|WS_VSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL,0,0,0,0,g_hwnd,(HMENU)(INT_PTR)ID_LOG,hInst,0);
    SendMessageW(g_hLog,WM_SETFONT,(WPARAM)g_font,1);
    g_hFooter=mk_label(0,0,0,0,L"Moment Organizer v1.13  -  by Abu Yousuf Pranto");
    /* default folders */
    wchar_t docs[1024]; SHGetFolderPathW(NULL,CSIDL_MYPICTURES,NULL,0,docs);
    SetWindowTextW(g_hSrc,docs);
    wchar_t dstDef[1100]; swprintf(dstDef,1099,L"%ls\\Sorted Moments",docs); SetWindowTextW(g_hDst,dstDef);
    /* defaults for options */
    memset(&g_opt,0,sizeof(g_opt));
    g_opt.structure=0; g_opt.dup=0; g_opt.noexif=0; g_opt.subfolders=1;
    /* v1.8: dark-mode face painting for combos, date pickers and group
       boxes (subclass procs paint only when g_dark, light mode is
       untouched - see ComboDarkSubclass / DtpDarkSubclass /
       GroupDarkSubclass). */
    SetWindowSubclass(g_hStruct,ComboDarkSubclass,1,0);
    SetWindowSubclass(g_hDup,ComboDarkSubclass,2,0);
    SetWindowSubclass(g_hNoExif,ComboDarkSubclass,3,0);
    SetWindowSubclass(g_hFrom,DtpDarkSubclass,1,0);
    SetWindowSubclass(g_hTo,DtpDarkSubclass,2,0);
    SetWindowSubclass(g_hGrpImg,GroupDarkSubclass,1,0);
    SetWindowSubclass(g_hGrpVid,GroupDarkSubclass,2,0);
    LayoutControls();
    UpdatePreview();
    ApplyTheme();
    LayoutControls();
    LogMsg(L"Moment Organizer ready. Choose Source + Destination, then FIND FILES.");
    DrainLog();
    ShowWindow(g_hwnd,show); UpdateWindow(g_hwnd);
    ShowKindnessOnce();
    MSG m; while(GetMessageW(&m,NULL,0,0)){ TranslateMessage(&m); DispatchMessageW(&m); }
    return (int)m.wParam;
}
