#include <windows.h>
#include <windowsx.h>
#include "my_editor.h"
#include "app_controller.h"

namespace
{
    constexpr wchar_t kWindowClassName[] = L"Lab4Variant23WindowClass";
}

// Варіант 23 (непарний номер у журналі) — глобальний статичний об'єкт класу MyEditor
MyEditor ED;
AppController controller(ED);

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        controller.OnCreate(hWnd, cs->hInstance);
        return 0;
    }
    case WM_SIZE:
        controller.OnSize(hWnd);
        return 0;
    case WM_COMMAND:
        controller.OnCommand(hWnd, wParam);
        return 0;
    case WM_INITMENUPOPUP:
        controller.OnInitMenuPopup(hWnd, wParam);
        return 0;
    case WM_NOTIFY:
        controller.OnNotify(hWnd, wParam, lParam);
        return 0;
    case WM_PAINT:
        controller.OnPaint(hWnd);
        return 0;
    case WM_LBUTTONDOWN:
        controller.OnLButtonDown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_MOUSEMOVE:
        controller.OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_LBUTTONUP:
        controller.OnLButtonUp(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;
    case WM_DESTROY:
        controller.OnDestroy(hWnd);
        return 0;
    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE /*hPrevInstance*/, LPWSTR /*lpCmdLine*/, int nCmdShow)
{
    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wcex.lpszMenuName = nullptr;
    wcex.lpszClassName = kWindowClassName;
    wcex.hIconSm = LoadIconW(nullptr, IDI_APPLICATION);

    if (!RegisterClassExW(&wcex))
    {
        return 1;
    }

    HWND hWnd = CreateWindowExW(
        0,
        kWindowClassName,
        L"Lab 4 - \u0412\u0430\u0440\u0456\u0430\u043d\u0442 23",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 960, 640,
        nullptr,
        nullptr,
        hInstance,
        nullptr);

    if (!hWnd)
    {
        return 1;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}
