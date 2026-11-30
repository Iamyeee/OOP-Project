#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <random>
#include <cmath>

namespace {

constexpr wchar_t kClassLab6[]    = L"Lab6ManagerWndClass";
constexpr wchar_t kClassObject2[] = L"Lab6Object2WndClass";
constexpr ULONG_PTR kCopyDataParamsId = 3001;

enum Lab6Msg : UINT {
    MSG_OBJ2_READY = WM_APP + 101
};

struct Variant3Params {
    int n;
    double minVal;
    double maxVal;
};

HWND g_hManager = nullptr;
std::vector<double> g_vec;
int g_n = 0;
double g_min = 0.0;
double g_max = 0.0;
std::wstring g_status = L"Очікування параметрів від Lab6...";

std::wstring FormatDouble(double val) {
    if (std::fabs(val) < 1e-12) val = 0.0;
    std::wostringstream oss;
    oss << std::fixed << std::setprecision(2) << val;
    return oss.str();
}

std::wstring BuildClipboardText() {
    std::wostringstream oss;
    oss << g_vec.size() << L"\r\n";
    for (size_t i = 0; i < g_vec.size(); ++i) {
        oss << std::fixed << std::setprecision(6) << g_vec[i];
        if (i + 1 < g_vec.size()) {
            oss << L"\r\n";
        }
    }
    return oss.str();
}

bool PutUnicodeTextToClipboard(HWND hWnd, const std::wstring& text) {
    if (text.empty()) return false;
    const size_t chars = text.size() + 1;
    const size_t bytes = chars * sizeof(wchar_t);

    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hMem) return false;

    void* pDst = GlobalLock(hMem);
    if (!pDst) {
        GlobalFree(hMem);
        return false;
    }
    memcpy(pDst, text.c_str(), bytes);
    GlobalUnlock(hMem);

    if (!OpenClipboard(hWnd)) {
        GlobalFree(hMem);
        return false;
    }
    if (!EmptyClipboard()) {
        CloseClipboard();
        GlobalFree(hMem);
        return false;
    }
    if (!SetClipboardData(CF_UNICODETEXT, hMem)) {
        CloseClipboard();
        GlobalFree(hMem);
        return false;
    }
    CloseClipboard();
    return true;
}

void GenerateAndPublish(HWND hWnd, int n, double minVal, double maxVal) {
    if (n <= 0) n = 1;
    if (n > 10000) n = 10000;
    if (minVal > maxVal) {
        double tmp = minVal;
        minVal = maxVal;
        maxVal = tmp;
    }

    g_n = n;
    g_min = minVal;
    g_max = maxVal;
    g_vec.resize(static_cast<size_t>(n));

    static std::mt19937_64 rng(std::random_device{}());
    std::uniform_real_distribution<double> dist(minVal, maxVal);
    for (int i = 0; i < n; ++i) {
        g_vec[static_cast<size_t>(i)] = dist(rng);
    }

    const std::wstring clipText = BuildClipboardText();
    const bool okClip = PutUnicodeTextToClipboard(hWnd, clipText);

    g_status = okClip
        ? L"Вектор сформовано та записано в Clipboard"
        : L"Помилка запису в Clipboard";

    InvalidateRect(hWnd, nullptr, TRUE);
    UpdateWindow(hWnd);

    HWND hMgr = g_hManager ? g_hManager : FindWindowW(kClassLab6, nullptr);
    if (hMgr && IsWindow(hMgr)) {
        g_hManager = hMgr;
        PostMessageW(hMgr, MSG_OBJ2_READY, 0, reinterpret_cast<LPARAM>(hWnd));
    }
}

void DrawVectorGrid(HDC hdc, const RECT& rc) {
    SetBkMode(hdc, TRANSPARENT);
    HFONT hFont = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    HFONT hOldFont = static_cast<HFONT>(SelectObject(hdc, hFont));

    std::wostringstream hdr;
    hdr << L"Object2 (Варіант 3): n = " << g_n
        << L", діапазон [" << FormatDouble(g_min) << L" .. " << FormatDouble(g_max) << L"]";
    TextOutW(hdc, 12, 10, hdr.str().c_str(), static_cast<int>(hdr.str().size()));
    TextOutW(hdc, 12, 30, g_status.c_str(), static_cast<int>(g_status.size()));

    if (g_vec.empty()) {
        SelectObject(hdc, hOldFont);
        return;
    }

    const int topY = 58;
    const int leftX = 12;
    const int colWidth = 135;
    const int rowHeight = 20;
    const int width = rc.right - rc.left - leftX * 2;
    const int height = rc.bottom - rc.top - topY - 10;

    int cols = (width > colWidth) ? (width / colWidth) : 1;
    if (cols < 1) cols = 1;
    int rowsPerCol = (height > rowHeight) ? (height / rowHeight) : 1;
    if (rowsPerCol < 1) rowsPerCol = 1;

    const size_t total = g_vec.size();
    for (size_t i = 0; i < total; ++i) {
        const int col = static_cast<int>(i) / rowsPerCol;
        const int row = static_cast<int>(i) % rowsPerCol;
        if (col >= cols) break;

        const int x = leftX + col * colWidth;
        const int y = topY + row * rowHeight;

        std::wostringstream cell;
        cell << L"[" << i << L"] = " << FormatDouble(g_vec[i]);
        TextOutW(hdc, x, y, cell.str().c_str(), static_cast<int>(cell.str().size()));
    }

    if (static_cast<size_t>(cols * rowsPerCol) < total) {
        std::wstring more = L"... показано не всі елементи (змініть розмір вікна)";
        TextOutW(hdc, leftX, rc.bottom - 24, more.c_str(), static_cast<int>(more.size()));
    }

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
        if (cds && cds->dwData == kCopyDataParamsId && cds->cbData == sizeof(Variant3Params) && cds->lpData) {
            const auto* p = static_cast<const Variant3Params*>(cds->lpData);
            GenerateAndPublish(hWnd, p->n, p->minVal, p->maxVal);
            return TRUE;
        }
        return FALSE;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);
        DrawVectorGrid(hdc, rc);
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
    wc.lpszClassName = kClassObject2;

    if (!RegisterClassExW(&wc)) return 0;

    HWND hWnd = CreateWindowExW(
        0,
        kClassObject2,
        L"Object2 — Генератор вектора (Clipboard)",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 520, 420,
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