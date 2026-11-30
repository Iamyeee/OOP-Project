#include <windows.h>
#include <windowsx.h>
#include "my_editor.h"
#include "my_table.h"
#include "shape.h"
#include "line_oo_shape.h"
#include "cube_shape.h"

enum CommandId {
    IDM_SHAPE_POINT = 1001,
    IDM_SHAPE_LINE = 1002,
    IDM_SHAPE_RECT = 1003,
    IDM_SHAPE_ELLIPSE = 1004,
    IDM_SHAPE_LINEOO = 1005,
    IDM_SHAPE_CUBE = 1006,
    IDM_EDIT_CLEAR = 1010,
    IDM_VIEW_TABLE = 1020,
    IDM_FILE_EXIT = 1030
};

namespace {
    HINSTANCE g_hInst = nullptr;

    void OnEditorShapeAdded(const wchar_t* name, long x1, long y1, long x2, long y2, void* /*userData*/) {
        MyTable::getInstance().Add(name, x1, y1, x2, y2);
    }

    HMENU BuildMainMenu() {
        HMENU hMenuBar = CreateMenu();

        HMENU hFileMenu = CreatePopupMenu();
        AppendMenuW(hFileMenu, MF_STRING, IDM_FILE_EXIT, L"Вихід");

        HMENU hShapesMenu = CreatePopupMenu();
        AppendMenuW(hShapesMenu, MF_STRING, IDM_SHAPE_POINT, L"Точка");
        AppendMenuW(hShapesMenu, MF_STRING, IDM_SHAPE_LINE, L"Лінія");
        AppendMenuW(hShapesMenu, MF_STRING, IDM_SHAPE_RECT, L"Прямокутник");
        AppendMenuW(hShapesMenu, MF_STRING, IDM_SHAPE_ELLIPSE, L"Еліпс");
        AppendMenuW(hShapesMenu, MF_STRING, IDM_SHAPE_LINEOO, L"Лінія з колами");
        AppendMenuW(hShapesMenu, MF_STRING, IDM_SHAPE_CUBE, L"Куб");
        AppendMenuW(hShapesMenu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(hShapesMenu, MF_STRING, IDM_EDIT_CLEAR, L"Очистити полотно");

        HMENU hViewMenu = CreatePopupMenu();
        AppendMenuW(hViewMenu, MF_STRING, IDM_VIEW_TABLE, L"Таблиця об'єктів");

        AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hFileMenu), L"Файл");
        AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hShapesMenu), L"Фігури");
        AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hViewMenu), L"Вікно");

        return hMenuBar;
    }

    void UpdateMenuChecks(HWND hwnd) {
        HMENU hMenu = GetMenu(hwnd);
        if (!hMenu) return;

        int activeCmd = MyEditor::getInstance().GetActiveCommandId();
        const int shapeIds[] = {
            IDM_SHAPE_POINT,
            IDM_SHAPE_LINE,
            IDM_SHAPE_RECT,
            IDM_SHAPE_ELLIPSE,
            IDM_SHAPE_LINEOO,
            IDM_SHAPE_CUBE
        };

        for (int id : shapeIds) {
            CheckMenuItem(hMenu, id, MF_BYCOMMAND | (id == activeCmd ? MF_CHECKED : MF_UNCHECKED));
        }

        CheckMenuItem(
            hMenu,
            IDM_VIEW_TABLE,
            MF_BYCOMMAND | (MyTable::getInstance().IsOpen() ? MF_CHECKED : MF_UNCHECKED)
        );
    }

    void SelectShape(HWND hwnd, int cmdId) {
        MyEditor& editor = MyEditor::getInstance();
        editor.SetActiveCommandId(cmdId);

        switch (cmdId) {
        case IDM_SHAPE_POINT:   editor.Start(new PointShape()); break;
        case IDM_SHAPE_LINE:    editor.Start(new LineShape()); break;
        case IDM_SHAPE_RECT:    editor.Start(new RectShape()); break;
        case IDM_SHAPE_ELLIPSE: editor.Start(new EllipseShape()); break;
        case IDM_SHAPE_LINEOO:  editor.Start(new LineOOShape()); break;
        case IDM_SHAPE_CUBE:    editor.Start(new CubeShape()); break;
        default: break;
        }

        UpdateMenuChecks(hwnd);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        SelectShape(hwnd, IDM_SHAPE_LINE);
        return 0;
    }

    case WM_COMMAND: {
        int cmdId = LOWORD(wParam);
        switch (cmdId) {
        case IDM_SHAPE_POINT:
        case IDM_SHAPE_LINE:
        case IDM_SHAPE_RECT:
        case IDM_SHAPE_ELLIPSE:
        case IDM_SHAPE_LINEOO:
        case IDM_SHAPE_CUBE:
            SelectShape(hwnd, cmdId);
            return 0;

        case IDM_EDIT_CLEAR:
            MyEditor::getInstance().ClearShapes();
            MyTable::getInstance().Clear();
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;

        case IDM_VIEW_TABLE:
            MyTable::getInstance().Toggle(hwnd, g_hInst);
            UpdateMenuChecks(hwnd);
            return 0;

        case IDM_FILE_EXIT:
            DestroyWindow(hwnd);
            return 0;
        }
        break;
    }

    case WM_LBUTTONDOWN: {
        int x = GET_X_LPARAM(lParam);
        int y = GET_Y_LPARAM(lParam);
        MyEditor::getInstance().OnMouseDown(hwnd, x, y);
        return 0;
    }

    case WM_MOUSEMOVE: {
        int x = GET_X_LPARAM(lParam);
        int y = GET_Y_LPARAM(lParam);
        MyEditor::getInstance().OnMouseMove(hwnd, x, y);
        return 0;
    }

    case WM_LBUTTONUP: {
        int x = GET_X_LPARAM(lParam);
        int y = GET_Y_LPARAM(lParam);
        MyEditor::getInstance().OnMouseUp(hwnd, x, y, OnEditorShapeAdded, nullptr);
        return 0;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        MyEditor::getInstance().OnPaint(hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY: {
       
        MyTable::getInstance().Close();
        PostQuitMessage(0);
        return 0;
    }
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE /*hPrevInstance*/,
    _In_ LPWSTR /*lpCmdLine*/,
    _In_ int nCmdShow
) {
    g_hInst = hInstance;

    const wchar_t CLASS_NAME[] = L"Lab5EditorWindowClass";

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = CLASS_NAME;

    RegisterClassExW(&wc);

    HMENU hMenu = BuildMainMenu();
    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Лабораторна робота №5 — Графічний редактор",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 960, 640,
        nullptr,
        hMenu,
        hInstance,
        nullptr
    );

    if (!hwnd) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        
        if (!IsDialogMessageW(nullptr, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    return static_cast<int>(msg.wParam);
}
