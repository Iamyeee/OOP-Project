#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

namespace {

constexpr wchar_t kClassLab6[]    = L"Lab6ManagerWndClass";
constexpr wchar_t kClassObject2[] = L"Lab6Object2WndClass";
constexpr wchar_t kClassObject3[] = L"Lab6Object3WndClass";

constexpr wchar_t kExeObject2[] = L"Object2.exe";
constexpr wchar_t kExeObject3[] = L"Object3.exe";

constexpr ULONG_PTR kCopyDataParamsId = 3001;

enum Lab6Msg : UINT {
    MSG_OBJ2_READY = WM_APP + 101,
    MSG_OBJ3_READY = WM_APP + 102,
    MSG_RUN_STEP3  = WM_APP + 103
};

struct Variant3Params {
    int n;
    double minVal;
    double maxVal;
};

constexpr UINT kMenuRunVariant3 = 1001;
constexpr UINT kMenuExitApp     = 1002;

constexpr int kDlgIdEditN   = 2001;
constexpr int kDlgIdEditMin = 2002;
constexpr int kDlgIdEditMax = 2003;
constexpr int kDlgIdBtnOk   = IDOK;
constexpr int kDlgIdBtnCan  = IDCANCEL;

HWND g_hObj2 = nullptr;
HWND g_hObj3 = nullptr;
Variant3Params g_params{ 20, -10.0, 10.0 };
bool g_hasParams = false;
std::wstring g_stateText = L"Оберіть пункт меню «Керування -> Ввести параметри (Варіант 3)...» для запуску.";

std::wstring GetOwnDirectory() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring full(path);
    size_t pos = full.find_last_of(L"\\/");
    return (pos != std::wstring::npos) ? full.substr(0, pos + 1) : L"";
}

HWND EnsureComponentRunning(HWND hManager, const wchar_t* className, const wchar_t* exeName, HWND& cachedHwnd) {
    if (cachedHwnd && IsWindow(cachedHwnd)) {
        return cachedHwnd;
    }

    HWND hFound = FindWindowW(className, nullptr);
    if (hFound && IsWindow(hFound)) {
        cachedHwnd = hFound;
        return cachedHwnd;
    }

    const std::wstring exePath = GetOwnDirectory() + exeName;
    std::wstring cmdLine = L"\"" + exePath + L"\" " + std::to_wstring(reinterpret_cast<unsigned long long>(hManager));

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOW;

    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> cmdBuf(cmdLine.begin(), cmdLine.end());
    cmdBuf.push_back(L'\0');

    BOOL ok = CreateProcessW(
        exePath.c_str(),
        cmdBuf.data(),
        nullptr,
        nullptr,
        FALSE,
        0,
        nullptr,
        GetOwnDirectory().c_str(),
        &si,
        &pi
    );

    if (!ok) {
        std::vector<wchar_t> fallbackBuf(exeName, exeName + wcslen(exeName) + 1);
        ok = CreateProcessW(
            nullptr,
            fallbackBuf.data(),
            nullptr,
            nullptr,
            FALSE,
            0,
            nullptr,
            nullptr,
            &si,
            &pi
        );
    }

    if (ok) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        WaitForInputIdle(GetCurrentProcess(), 50);
        for (int attempt = 0; attempt < 50; ++attempt) {
            hFound = FindWindowW(className, nullptr);
            if (hFound && IsWindow(hFound)) {
                cachedHwnd = hFound;
                return cachedHwnd;
            }
            Sleep(30);
        }
    }

    return nullptr;
}

bool SendParamsCopyData(HWND hDest, HWND hSrc, const Variant3Params& params) {
    if (!hDest || !IsWindow(hDest)) return false;
    COPYDATASTRUCT cds{};
    cds.dwData = kCopyDataParamsId;
    cds.cbData = sizeof(Variant3Params);
    cds.lpData = const_cast<Variant3Params*>(&params);
    LRESULT res = SendMessageW(hDest, WM_COPYDATA, reinterpret_cast<WPARAM>(hSrc), reinterpret_cast<LPARAM>(&cds));
    return res != FALSE;
}

void ArrangeWindows(HWND hManager, HWND hObj2, HWND hObj3) {
    const int sw = GetSystemMetrics(SM_CXSCREEN);
    const int sh = GetSystemMetrics(SM_CYSCREEN);
    const int workH = sh - 40;
    const int leftW = sw / 3;
    const int rightW = sw - leftW;
    const int halfH = workH / 2;

    if (hManager && IsWindow(hManager)) {
        ShowWindow(hManager, SW_SHOW);
        MoveWindow(hManager, 0, 0, leftW, workH, TRUE);
    }
    if (hObj2 && IsWindow(hObj2)) {
        ShowWindow(hObj2, SW_SHOW);
        MoveWindow(hObj2, leftW, 0, rightW, halfH, TRUE);
    }
    if (hObj3 && IsWindow(hObj3)) {
        ShowWindow(hObj3, SW_SHOW);
        MoveWindow(hObj3, leftW, halfH, rightW, workH - halfH, TRUE);
    }
}

void CloseChildComponents() {
    HWND h2 = g_hObj2 ? g_hObj2 : FindWindowW(kClassObject2, nullptr);
    if (h2 && IsWindow(h2)) {
        PostMessageW(h2, WM_CLOSE, 0, 0);
    }
    HWND h3 = g_hObj3 ? g_hObj3 : FindWindowW(kClassObject3, nullptr);
    if (h3 && IsWindow(h3)) {
        PostMessageW(h3, WM_CLOSE, 0, 0);
    }
}

struct ParamsDialogData {
    Variant3Params params;
    bool accepted = false;
};

void AddDialogRow(HWND hDlg, int y, const wchar_t* label, int editId, const std::wstring& initialText) {
    CreateWindowExW(
        0, L"STATIC", label,
        WS_CHILD | WS_VISIBLE,
        16, y + 3, 120, 20,
        hDlg, nullptr, GetModuleHandleW(nullptr), nullptr
    );
    CreateWindowExW(
        WS_EX_CLIENTEDGE, L"EDIT", initialText.c_str(),
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
        142, y, 130, 22,
        hDlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(editId)), GetModuleHandleW(nullptr), nullptr
    );
}

std::wstring DoubleToEditStr(double v) {
    if (std::fabs(v) < 1e-12) v = 0.0;
    std::wostringstream oss;
    oss << std::setprecision(6) << v;
    return oss.str();
}

bool TryParseDouble(const std::wstring& s, double& out) {
    std::wstring norm = s;
    for (wchar_t& ch : norm) {
        if (ch == L',') ch = L'.';
    }
    wchar_t* endPtr = nullptr;
    double val = wcstod(norm.c_str(), &endPtr);
    if (norm.empty() || endPtr == norm.c_str() || !std::isfinite(val)) return false;
    while (*endPtr == L' ' || *endPtr == L'\t') ++endPtr;
    if (*endPtr != L'\0') return false;
    out = val;
    return true;
}

bool TryParseInt(const std::wstring& s, int& out) {
    wchar_t* endPtr = nullptr;
    long val = wcstol(s.c_str(), &endPtr, 10);
    if (s.empty() || endPtr == s.c_str()) return false;
    while (*endPtr == L' ' || *endPtr == L'\t') ++endPtr;
    if (*endPtr != L'\0') return false;
    out = static_cast<int>(val);
    return true;
}

INT_PTR CALLBACK ParamsDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_INITDIALOG: {
        auto* data = reinterpret_cast<ParamsDialogData*>(lParam);
        SetWindowLongPtrW(hDlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(data));
        AddDialogRow(hDlg, 18, L"Кількість n:", kDlgIdEditN, std::to_wstring(data->params.n));
        AddDialogRow(hDlg, 50, L"Мінімум (Min):", kDlgIdEditMin, DoubleToEditStr(data->params.minVal));
        AddDialogRow(hDlg, 82, L"Максимум (Max):", kDlgIdEditMax, DoubleToEditStr(data->params.maxVal));
        CreateWindowExW(
            0, L"BUTTON", L"Так",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
            66, 122, 90, 26,
            hDlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(kDlgIdBtnOk)), GetModuleHandleW(nullptr), nullptr
        );
        CreateWindowExW(
            0, L"BUTTON", L"Скасувати",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            168, 122, 104, 26,
            hDlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(kDlgIdBtnCan)), GetModuleHandleW(nullptr), nullptr
        );
        SetFocus(GetDlgItem(hDlg, kDlgIdEditN));
        return FALSE;
    }
    case WM_COMMAND: {
        const WORD id = LOWORD(wParam);
        if (id == kDlgIdBtnOk) {
            auto* data = reinterpret_cast<ParamsDialogData*>(GetWindowLongPtrW(hDlg, GWLP_USERDATA));
            wchar_t bufN[64]{}, bufMin[64]{}, bufMax[64]{};
            GetDlgItemTextW(hDlg, kDlgIdEditN, bufN, 64);
            GetDlgItemTextW(hDlg, kDlgIdEditMin, bufMin, 64);
            GetDlgItemTextW(hDlg, kDlgIdEditMax, bufMax, 64);

            int nVal = 0;
            double minV = 0.0, maxV = 0.0;
            if (!TryParseInt(bufN, nVal) || nVal < 1 || nVal > 10000) {
                MessageBoxW(hDlg, L"Введіть ціле n у межах від 1 до 10000.", L"Помилка вводу", MB_ICONWARNING);
                return TRUE;
            }
            if (!TryParseDouble(bufMin, minV) || !TryParseDouble(bufMax, maxV)) {
                MessageBoxW(hDlg, L"Введіть коректні дійсні числа Min та Max.", L"Помилка вводу", MB_ICONWARNING);
                return TRUE;
            }
            if (minV > maxV) {
                double tmp = minV;
                minV = maxV;
                maxV = tmp;
            }
            if (data) {
                data->params.n = nVal;
                data->params.minVal = minV;
                data->params.maxVal = maxV;
                data->accepted = true;
            }
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (id == kDlgIdBtnCan) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    case WM_CLOSE:
        EndDialog(hDlg, IDCANCEL);
        return TRUE;
    }
    return FALSE;
}

bool ShowVariant3Dialog(HWND hOwner, Variant3Params& inOutParams) {
    struct DlgTemplate {
        DLGTEMPLATE dlg;
        WORD menu;
        WORD wndClass;
        wchar_t title[32];
    };
    DlgTemplate tpl{};
    tpl.dlg.style = DS_MODALFRAME | DS_CENTER | WS_POPUP | WS_CAPTION | WS_SYSMENU;
    tpl.dlg.dwExtendedStyle = 0;
    tpl.dlg.cdit = 0;
    tpl.dlg.x = 0;
    tpl.dlg.y = 0;
    tpl.dlg.cx = 160;
    tpl.dlg.cy = 102;
    tpl.menu = 0;
    tpl.wndClass = 0;
    wcscpy_s(tpl.title, L"Параметри (Варіант 3)");

    ParamsDialogData data;
    data.params = inOutParams;
    data.accepted = false;

    DialogBoxIndirectParamW(
        GetModuleHandleW(nullptr),
        reinterpret_cast<LPCDLGTEMPLATEW>(&tpl),
        hOwner,
        ParamsDlgProc,
        reinterpret_cast<LPARAM>(&data)
    );

    if (data.accepted) {
        inOutParams = data.params;
        return true;
    }
    return false;
}

void StartScenario(HWND hWnd) {
    Variant3Params candidate = g_params;
    if (!ShowVariant3Dialog(hWnd, candidate)) {
        return;
    }

    g_params = candidate;
    g_hasParams = true;
    g_stateText = L"Запуск та пошук Object2 і Object3...";
    InvalidateRect(hWnd, nullptr, TRUE);
    UpdateWindow(hWnd);

    HWND h2 = EnsureComponentRunning(hWnd, kClassObject2, kExeObject2, g_hObj2);
    HWND h3 = EnsureComponentRunning(hWnd, kClassObject3, kExeObject3, g_hObj3);

    if (!h2) {
        g_stateText = L"Помилка: не вдалося знайти або запустити Object2.exe";
        InvalidateRect(hWnd, nullptr, TRUE);
        return;
    }
    if (!h3) {
        g_stateText = L"Помилка: не вдалося знайти або запустити Object3.exe";
        InvalidateRect(hWnd, nullptr, TRUE);
        return;
    }

    ArrangeWindows(hWnd, h2, h3);

    g_stateText = L"Передача параметрів у Object2...";
    InvalidateRect(hWnd, nullptr, TRUE);
    UpdateWindow(hWnd);

    if (!SendParamsCopyData(h2, hWnd, g_params)) {
        g_stateText = L"Помилка передачі параметрів у Object2";
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

HMENU BuildAppMenu() {
    HMENU hBar = CreateMenu();
    HMENU hSub = CreatePopupMenu();
    AppendMenuW(hSub, MF_STRING, kMenuRunVariant3, L"Ввести параметри (Варіант 3)...");
    AppendMenuW(hSub, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hSub, MF_STRING, kMenuExitApp, L"Вихід");
    AppendMenuW(hBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hSub), L"Керування");
    return hBar;
}

void DrawManagerInfo(HDC hdc, const RECT& rc) {
    SetBkMode(hdc, TRANSPARENT);
    HFONT hFont = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    HFONT hOldFont = static_cast<HFONT>(SelectObject(hdc, hFont));

    std::wstring header = L"Lab6 — Менеджер системи (Варіант 3)";
    TextOutW(hdc, 14, 14, header.c_str(), static_cast<int>(header.size()));
    TextOutW(hdc, 14, 38, g_stateText.c_str(), static_cast<int>(g_stateText.size()));

    if (g_hasParams) {
        std::wostringstream oss;
        oss << L"Останні параметри: n = " << g_params.n
            << L", Min = " << DoubleToEditStr(g_params.minVal)
            << L", Max = " << DoubleToEditStr(g_params.maxVal);
        TextOutW(hdc, 14, 68, oss.str().c_str(), static_cast<int>(oss.str().size()));
    }

    std::wstring hint = L"Меню: Керування -> Ввести параметри (Варіант 3)...";
    TextOutW(hdc, 14, rc.bottom - 28, hint.c_str(), static_cast<int>(hint.size()));

    SelectObject(hdc, hOldFont);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        SetMenu(hWnd, BuildAppMenu());
        return 0;
    case WM_COMMAND: {
        const WORD id = LOWORD(wParam);
        if (id == kMenuRunVariant3) {
            StartScenario(hWnd);
            return 0;
        }
        if (id == kMenuExitApp) {
            DestroyWindow(hWnd);
            return 0;
        }
        break;
    }
    case MSG_OBJ2_READY: {
        HWND h2 = reinterpret_cast<HWND>(lParam);
        if (h2 && IsWindow(h2)) g_hObj2 = h2;

        HWND h3 = EnsureComponentRunning(hWnd, kClassObject3, kExeObject3, g_hObj3);
        ArrangeWindows(hWnd, g_hObj2, h3);

        if (h3 && IsWindow(h3)) {
            g_stateText = L"Object2 записав дані в Clipboard. Запуск побудови графіка в Object3...";
            InvalidateRect(hWnd, nullptr, TRUE);
            UpdateWindow(hWnd);
            PostMessageW(h3, MSG_RUN_STEP3, 0, reinterpret_cast<LPARAM>(hWnd));
        }
        return 0;
    }
    case MSG_OBJ3_READY: {
        HWND h3 = reinterpret_cast<HWND>(lParam);
        if (h3 && IsWindow(h3)) g_hObj3 = h3;
        ArrangeWindows(hWnd, g_hObj2, g_hObj3);
        g_stateText = L"Готово! Дані оброблено, графік побудовано.";
        InvalidateRect(hWnd, nullptr, TRUE);
        UpdateWindow(hWnd);
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);
        DrawManagerInfo(hdc, rc);
        EndPaint(hWnd, &ps);
        return 0;
    }
    case WM_SIZE:
        InvalidateRect(hWnd, nullptr, TRUE);
        return 0;
    case WM_DESTROY:
        CloseChildComponents();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = kClassLab6;

    if (!RegisterClassExW(&wc)) return 0;

    HWND hWnd = CreateWindowExW(
        0,
        kClassLab6,
        L"Lab6 — Керуючий об'єкт",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 420, 360,
        nullptr, nullptr, hInstance, nullptr
    );
    if (!hWnd) return 0;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
