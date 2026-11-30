#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include "app_controller.h"

namespace
{
    constexpr wchar_t kWindowClassName[] = L"Lab3WindowClass";
    constexpr wchar_t kWindowTitle[] = L"Lab 3 — Варіант 24";

    LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        AppController* controller = reinterpret_cast<AppController*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));

        switch (message)
        {
        case WM_NCCREATE:
        {
            CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            controller = static_cast<AppController*>(cs->lpCreateParams);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(controller));
            return TRUE;
        }

        case WM_CREATE:
            if (controller)
            {
                CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
                controller->OnCreate(hWnd, cs->hInstance);
            }
            return 0;

        case WM_SIZE:
            if (controller)
            {
                controller->OnSize(hWnd);
            }
            return 0;

        case WM_INITMENUPOPUP:
            if (controller)
            {
                controller->OnInitMenuPopup(hWnd, wParam);
            }
            return 0;

        case WM_NOTIFY:
            if (controller)
            {
                controller->OnNotify(hWnd, wParam, lParam);
            }
            return 0;

        case WM_COMMAND:
            if (controller)
            {
                controller->OnCommand(hWnd, wParam);
            }
            return 0;

        case WM_LBUTTONDOWN:
            if (controller)
            {
                controller->OnLButtonDown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            }
            return 0;

        case WM_MOUSEMOVE:
            if (controller)
            {
                controller->OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            }
            return 0;

        case WM_LBUTTONUP:
            if (controller)
            {
                controller->OnLButtonUp(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            }
            return 0;

        case WM_PAINT:
            if (controller)
            {
                controller->OnPaint(hWnd);
            }
            return 0;

        case WM_DESTROY:
            if (controller)
            {
                controller->OnDestroy(hWnd);
            }
            return 0;

        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }
    }
}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    InitCommonControls();

    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wcex.lpszClassName = kWindowClassName;

    RegisterClassExW(&wcex);

    AppController controller;

    HWND hWnd = CreateWindowExW(
        0,
        kWindowClassName,
        kWindowTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        900,
        600,
        nullptr,
        nullptr,
        hInstance,
        &controller);

    if (!hWnd)
    {
        return FALSE;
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
