#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cmath>

namespace {

constexpr wchar_t kClassLab6[]    = L"Lab6ManagerWndClass";
constexpr wchar_t kClassObject3[] = L"Lab6Object3WndClass";
constexpr ULONG_PTR kCopyDataParamsId = 3001;

enum Lab6Msg : UINT {
    MSG_OBJ3_READY = WM_APP + 102,
    MSG_RUN_STEP3  = WM_APP + 103
};

HWND g_hManager = nullptr;
std::vector<double> g_vec;
std::wstring g_status = L"Очікування сигналу від Lab6...";

bool GetUnicodeTextFromClipboard(HWND hWnd, std::wstring& outText) {
    outText.clear();
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) return false;
    if (!OpenClipboard(hWnd)) return false;

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (!hData) {
        CloseClipboard();
        return false;
    }

    const wchar_t* pText = static_cast<const wchar_t*>(GlobalLock(hData));
    if (!pText) {
        CloseClipboard();
        return false;
    }

    outText.assign(pText);
    GlobalUnlock(hData);
    CloseClipboard();
    return true;
}

bool ParseVectorFromText(const std::wstring& text, std::vector<double>& outVec) {
    outVec.clear();
    std::wistringstream iss(text);
    size_t declaredCount = 0;
    if (!(iss >> declaredCount)) return false;

    double val = 0.0;
    while (iss >> val) {
        outVec.push_back(val);
    }

    if (declaredCount > 0 && outVec.size() > declaredCount) {
        outVec.resize(declaredCount);
    }
    return !outVec.empty();
}

void ReadAndPlotFromClipboard(HWND hWnd) {
    std::wstring clipText;
    const bool okRead = GetUnicodeTextFromClipboard(hWnd, clipText);
    const bool okParse = okRead && ParseVectorFromText(clipText, g_vec);

    g_status = okParse
        ? L"Дані зчитано з Clipboard, графік y = f(x) побудовано"
        : L"Помилка читання або розбору даних з Clipboard";

    InvalidateRect(hWnd, nullptr, TRUE);
    UpdateWindow(hWnd);

    HWND hMgr = g_hManager ? g_hManager : FindWindowW(kClassLab6, nullptr);
    if (hMgr && IsWindow(hMgr)) {
        g_hManager = hMgr;
        PostMessageW(hMgr, MSG_OBJ3_READY, 0, reinterpret_cast<LPARAM>(hWnd));
    }
}

std::wstring FormatNum(double v, int prec = 2) {
    if (std::fabs(v) < 1e-12) v = 0.0;
    std::wostringstream oss;
    oss << std::fixed << std::setprecision(prec) << v;
    return oss.str();
}

void DrawGraph(HDC hdc, const RECT& rc) {
    SetBkMode(hdc, TRANSPARENT);
    HFONT hFont = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    HFONT hOldFont = static_cast<HFONT>(SelectObject(hdc, hFont));

    std::wstring title = L"Object3 (Варіант 3): графік y = f(x) (x — індекс, y — значення)";
    TextOutW(hdc, 12, 8, title.c_str(), static_cast<int>(title.size()));
    TextOutW(hdc, 12, 26, g_status.c_str(), static_cast<int>(g_status.size()));

    if (g_vec.empty()) {
        SelectObject(hdc, hOldFont);
        return;
    }

    const int leftMargin = 68;
    const int rightMargin = 24;
    const int topMargin = 54;
    const int bottomMargin = 46;

    const int plotLeft = rc.left + leftMargin;
    const int plotRight = rc.right - rightMargin;
    const int plotTop = rc.top + topMargin;
    const int plotBottom = rc.bottom - bottomMargin;

    if (plotRight <= plotLeft + 20 || plotBottom <= plotTop + 20) {
        SelectObject(hdc, hOldFont);
        return;
    }

    double yMin = g_vec[0];
    double yMax = g_vec[0];
    for (double v : g_vec) {
        if (v < yMin) yMin = v;
        if (v > yMax) yMax = v;
    }
    if (std::fabs(yMax - yMin) < 1e-12) {
        yMin -= 1.0;
        yMax += 1.0;
    } else {
        const double pad = (yMax - yMin) * 0.08;
        yMin -= pad;
        yMax += pad;
    }

    const size_t n = g_vec.size();
    const double xMin = 0.0;
    const double xMax = (n > 1) ? static_cast<double>(n - 1) : 1.0;

    auto mapX = [&](double x) -> int {
        const double t = (x - xMin) / (xMax - xMin);
        return plotLeft + static_cast<int>(std::lround(t * (plotRight - plotLeft)));
    };
    auto mapY = [&](double y) -> int {
        const double t = (y - yMin) / (yMax - yMin);
        return plotBottom - static_cast<int>(std::lround(t * (plotBottom - plotTop)));
    };

    HPEN hGridPen = CreatePen(PS_DOT, 1, RGB(215, 215, 215));
    HPEN hAxisPen = CreatePen(PS_SOLID, 2, RGB(40, 40, 40));
    HPEN hLinePen = CreatePen(PS_SOLID, 2, RGB(0, 102, 204));
    HPEN hOldPen = static_cast<HPEN>(SelectObject(hdc, hGridPen));

    const int yTicks = 5;
    for (int i = 0; i <= yTicks; ++i) {
        const double frac = static_cast<double>(i) / yTicks;
        const double yVal = yMin + frac * (yMax - yMin);
        const int py = mapY(yVal);

        SelectObject(hdc, hGridPen);
        MoveToEx(hdc, plotLeft, py, nullptr);
        LineTo(hdc, plotRight, py);

        SelectObject(hdc, hAxisPen);
        MoveToEx(hdc, plotLeft - 4, py, nullptr);
        LineTo(hdc, plotLeft + 4, py);

        std::wstring lbl = FormatNum(yVal, 2);
        TextOutW(hdc, rc.left + 8, py - 7, lbl.c_str(), static_cast<int>(lbl.size()));
    }

    const int xTicks = std::min<int>(static_cast<int>(n), 8);
    const int xStepDiv = (xTicks > 1) ? (xTicks - 1) : 1;
    for (int i = 0; i < xTicks; ++i) {
        const double xVal = (n == 1) ? 0.0 : (static_cast<double>(i) * (n - 1)) / xStepDiv;
        const int px = mapX(xVal);

        SelectObject(hdc, hGridPen);
        MoveToEx(hdc, px, plotTop, nullptr);
        LineTo(hdc, px, plotBottom);

        SelectObject(hdc, hAxisPen);
        MoveToEx(hdc, px, plotBottom - 4, nullptr);
        LineTo(hdc, px, plotBottom + 4);

        std::wstring lbl = std::to_wstring(static_cast<long long>(std::llround(xVal)));
        TextOutW(hdc, px - 8, plotBottom + 8, lbl.c_str(), static_cast<int>(lbl.size()));
    }

    SelectObject(hdc, hAxisPen);
    MoveToEx(hdc, plotLeft, plotTop, nullptr);
    LineTo(hdc, plotLeft, plotBottom);
    MoveToEx(hdc, plotLeft, plotBottom, nullptr);
    LineTo(hdc, plotRight, plotBottom);

    std::wstring xAxisTitle = L"x (індекс)";
    TextOutW(hdc, plotRight - 65, plotBottom + 24, xAxisTitle.c_str(), static_cast<int>(xAxisTitle.size()));

    std::wstring yAxisTitle = L"y";
    TextOutW(hdc, plotLeft - 22, plotTop - 16, yAxisTitle.c_str(), static_cast<int>(yAxisTitle.size()));

    SelectObject(hdc, hLinePen);
    for (size_t i = 0; i < n; ++i) {
        const int px = mapX(static_cast<double>(i));
        const int py = mapY(g_vec[i]);
        if (i == 0) {
            MoveToEx(hdc, px, py, nullptr);
        } else {
            LineTo(hdc, px, py);
        }
        Ellipse(hdc, px - 3, py - 3, px + 3, py + 3);
    }

    SelectObject(hdc, hOldPen);
    DeleteObject(hGridPen);
    DeleteObject(hAxisPen);
    DeleteObject(hLinePen);
    SelectObject(hdc, hOldFont);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        if (cs && cs->lpCreateParams) {
            g_hManager = reinterpret_cast<HWND>(cs->lpCreateParams);
        }
        if (!g_hManager) {
            g_hManager = FindWindowW(kClassLab6, nullptr);
        }
        return 0;
    }
    case WM_COPYDATA: {
        const COPYDATASTRUCT* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        if (cds && cds->dwData == kCopyDataParamsId) {
            return TRUE;
        }
        return FALSE;
    }
    case MSG_RUN_STEP3:
        ReadAndPlotFromClipboard(hWnd);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);
        DrawGraph(hdc, rc);
        EndPaint(hWnd, &ps);
        return 0;
    }
    case WM_SIZE:
        InvalidateRect(hWnd, nullptr, TRUE);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

HWND ParseManagerHwndFromCmdLine(const wchar_t* cmdLine) {
    if (!cmdLine || !*cmdLine) return nullptr;
    unsigned long long val = wcstoull(cmdLine, nullptr, 10);
    HWND h = reinterpret_cast<HWND>(static_cast<ULONG_PTR>(val));
    return (h && IsWindow(h)) ? h : nullptr;
}

}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR lpCmdLine, int nCmdShow) {
    HWND hMgrFromCmd = ParseManagerHwndFromCmdLine(lpCmdLine);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = kClassObject3;

    if (!RegisterClassExW(&wc)) return 0;

    HWND hWnd = CreateWindowExW(
        0,
        kClassObject3,
        L"Object3 — Графік y = f(x) (Clipboard)",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 560, 420,
        nullptr, nullptr, hInstance, hMgrFromCmd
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