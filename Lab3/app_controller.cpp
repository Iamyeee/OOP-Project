#include "app_controller.h"
#include <windowsx.h>

#pragma comment(lib, "comctl32.lib")

namespace
{
    constexpr int IDM_FILE_EXIT = 31001;
    constexpr int IDM_HELP_ABOUT = 31002;
}

void AppController::BuildMenu(HWND hWnd)
{
    hMainMenu = CreateMenu();
    HMENU hFileMenu = CreatePopupMenu();
    HMENU hObjectsMenu = CreatePopupMenu();
    HMENU hHelpMenu = CreatePopupMenu();

    // "Вихід"
    AppendMenuW(hFileMenu, MF_STRING, IDM_FILE_EXIT, L"\u0412\u0438\u0445\u0456\u0434");

    // "Крапка", "Лінія", "Прямокутник", "Еліпс"
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_POINT, L"\u041a\u0440\u0430\u043f\u043a\u0430");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_LINE, L"\u041b\u0456\u043d\u0456\u044f");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_RECT, L"\u041f\u0440\u044f\u043c\u043e\u043a\u0443\u0442\u043d\u0438\u043a");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_ELLIPSE, L"\u0415\u043b\u0456\u043f\u0441");

    // "Про програму"
    AppendMenuW(hHelpMenu, MF_STRING, IDM_HELP_ABOUT, L"\u041f\u0440\u043e \u043f\u0440\u043e\u0433\u0440\u0430\u043c\u0443");

    // "Файл", "Об’єкти", "Довідка"
    AppendMenuW(hMainMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hFileMenu), L"\u0424\u0430\u0439\u043b");
    AppendMenuW(hMainMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hObjectsMenu), L"\u041e\u0431\u2019\u0454\u043a\u0442\u0438");
    AppendMenuW(hMainMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hHelpMenu), L"\u0414\u043e\u0432\u0456\u0434\u043a\u0430");

    SetMenu(hWnd, hMainMenu);
}

void AppController::SyncToolbarButtons() const
{
    if (!hwndToolBar)
    {
        return;
    }

    ShapeType active = editor.GetShapeType();
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_POINT, active == ShapeType::Point ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_LINE, active == ShapeType::Line ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_RECT, active == ShapeType::Rect ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_ELLIPSE, active == ShapeType::Ellipse ? TRUE : FALSE);
}

void AppController::UpdateWindowCaption(HWND hWnd) const
{
    const wchar_t* typeName = L"\u041a\u0440\u0430\u043f\u043a\u0430";
    switch (editor.GetShapeType())
    {
    case ShapeType::Point:   typeName = L"\u041a\u0440\u0430\u043f\u043a\u0430"; break;
    case ShapeType::Line:    typeName = L"\u041b\u0456\u043d\u0456\u044f"; break;
    case ShapeType::Rect:    typeName = L"\u041f\u0440\u044f\u043c\u043e\u043a\u0443\u0442\u043d\u0438\u043a"; break;
    case ShapeType::Ellipse: typeName = L"\u0415\u043b\u0456\u043f\u0441"; break;
    }

    wchar_t title[256]{};
    // "Lab 3 - Варіант 23 [%s]"
    wsprintfW(title, L"Lab 3 - \u0412\u0430\u0440\u0456\u0430\u043d\u0442 23 [%s]", typeName);
    SetWindowTextW(hWnd, title);
}

void AppController::OnCreate(HWND hWnd, HINSTANCE /*hInst*/)
{
    BuildMenu(hWnd);

    TBBUTTON tbb[4];
    ZeroMemory(tbb, sizeof(tbb));

    tbb[0].iBitmap = STD_FILENEW;
    tbb[0].fsState = TBSTATE_ENABLED;
    tbb[0].fsStyle = TBSTYLE_BUTTON | TBSTYLE_CHECK;
    tbb[0].idCommand = ID_TOOL_SHAPE_POINT;

    tbb[1].iBitmap = STD_FILEOPEN;
    tbb[1].fsState = TBSTATE_ENABLED;
    tbb[1].fsStyle = TBSTYLE_BUTTON | TBSTYLE_CHECK;
    tbb[1].idCommand = ID_TOOL_SHAPE_LINE;

    tbb[2].iBitmap = STD_FILESAVE;
    tbb[2].fsState = TBSTATE_ENABLED;
    tbb[2].fsStyle = TBSTYLE_BUTTON | TBSTYLE_CHECK;
    tbb[2].idCommand = ID_TOOL_SHAPE_RECT;

    tbb[3].iBitmap = STD_PRINT;
    tbb[3].fsState = TBSTATE_ENABLED;
    tbb[3].fsStyle = TBSTYLE_BUTTON | TBSTYLE_CHECK;
    tbb[3].idCommand = ID_TOOL_SHAPE_ELLIPSE;

    hwndToolBar = CreateToolbarEx(
        hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_LAB3_TOOLBAR,
        1,
        HINST_COMMCTRL,
        IDB_STD_SMALL_COLOR,
        tbb,
        4,
        0, 0, 0, 0,
        sizeof(TBBUTTON));

    SyncToolbarButtons();
    UpdateWindowCaption(hWnd);
}

void AppController::OnSize(HWND hWnd)
{
    RECT rcClient{}, rcBar{};
    if (hwndToolBar)
    {
        GetClientRect(hWnd, &rcClient);
        GetWindowRect(hwndToolBar, &rcBar);
        MoveWindow(
            hwndToolBar,
            0,
            0,
            rcClient.right - rcClient.left,
            rcBar.bottom - rcBar.top,
            FALSE);
    }
}

void AppController::OnCommand(HWND hWnd, WPARAM wParam)
{
    int wmId = LOWORD(wParam);
    switch (wmId)
    {
    case IDM_SHAPE_POINT:
    case ID_TOOL_SHAPE_POINT:
        editor.SetShapeType(ShapeType::Point);
        SyncToolbarButtons();
        UpdateWindowCaption(hWnd);
        break;

    case IDM_SHAPE_LINE:
    case ID_TOOL_SHAPE_LINE:
        editor.SetShapeType(ShapeType::Line);
        SyncToolbarButtons();
        UpdateWindowCaption(hWnd);
        break;

    case IDM_SHAPE_RECT:
    case ID_TOOL_SHAPE_RECT:
        editor.SetShapeType(ShapeType::Rect);
        SyncToolbarButtons();
        UpdateWindowCaption(hWnd);
        break;

    case IDM_SHAPE_ELLIPSE:
    case ID_TOOL_SHAPE_ELLIPSE:
        editor.SetShapeType(ShapeType::Ellipse);
        SyncToolbarButtons();
        UpdateWindowCaption(hWnd);
        break;

    case IDM_FILE_EXIT:
        DestroyWindow(hWnd);
        break;

    case IDM_HELP_ABOUT:
        // "Лабораторна робота №3. Варіант 23 (Ж = 23).\nСтатичний масив Shape* pcshape[123] (N = 123)."
        MessageBoxW(
            hWnd,
            L"\u041b\u0430\u0431\u043e\u0440\u0430\u0442\u043e\u0440\u043d\u0430 \u0440\u043e\u0431\u043e\u0442\u0430 \u21163. \u0412\u0430\u0440\u0456\u0430\u043d\u0442 23 (\u0416 = 23).\n\u0421\u0442\u0430\u0442\u0438\u0447\u043d\u0438\u0439 \u043c\u0430\u0441\u0438\u0432 Shape* pcshape[123] (N = 123).",
            L"\u041f\u0440\u043e \u043f\u0440\u043e\u0433\u0440\u0430\u043c\u0443",
            MB_OK | MB_ICONINFORMATION);
        break;
    }
}

void AppController::OnInitMenuPopup(HWND /*hWnd*/, WPARAM wParam)
{
    HMENU hPopup = reinterpret_cast<HMENU>(wParam);
    if (!hPopup)
    {
        return;
    }

    ShapeType active = editor.GetShapeType();

    CheckMenuItem(hPopup, IDM_SHAPE_POINT, MF_BYCOMMAND | (active == ShapeType::Point ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_LINE, MF_BYCOMMAND | (active == ShapeType::Line ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_RECT, MF_BYCOMMAND | (active == ShapeType::Rect ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_ELLIPSE, MF_BYCOMMAND | (active == ShapeType::Ellipse ? MF_CHECKED : MF_UNCHECKED));
}

void AppController::OnNotify(HWND /*hWnd*/, WPARAM /*wParam*/, LPARAM lParam)
{
    LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
    if (!pnmh)
    {
        return;
    }

    if (pnmh->code == TTN_NEEDTEXTW)
    {
        LPTOOLTIPTEXTW lpttt = reinterpret_cast<LPTOOLTIPTEXTW>(lParam);
        switch (lpttt->hdr.idFrom)
        {
        case ID_TOOL_SHAPE_POINT:
            lstrcpyW(lpttt->szText, L"\u041a\u0440\u0430\u043f\u043a\u0430");
            break;
        case ID_TOOL_SHAPE_LINE:
            lstrcpyW(lpttt->szText, L"\u041b\u0456\u043d\u0456\u044f");
            break;
        case ID_TOOL_SHAPE_RECT:
            lstrcpyW(lpttt->szText, L"\u041f\u0440\u044f\u043c\u043e\u043a\u0443\u0442\u043d\u0438\u043a");
            break;
        case ID_TOOL_SHAPE_ELLIPSE:
            lstrcpyW(lpttt->szText, L"\u0415\u043b\u0456\u043f\u0441");
            break;
        default:
            lstrcpyW(lpttt->szText, L"\u0424\u0456\u0433\u0443\u0440\u0430");
            break;
        }
    }
    else if (pnmh->code == TTN_NEEDTEXTA)
    {
        LPTOOLTIPTEXTA lpttt = reinterpret_cast<LPTOOLTIPTEXTA>(lParam);
        switch (lpttt->hdr.idFrom)
        {
        case ID_TOOL_SHAPE_POINT:
            lstrcpyA(lpttt->szText, "Point");
            break;
        case ID_TOOL_SHAPE_LINE:
            lstrcpyA(lpttt->szText, "Line");
            break;
        case ID_TOOL_SHAPE_RECT:
            lstrcpyA(lpttt->szText, "Rectangle");
            break;
        case ID_TOOL_SHAPE_ELLIPSE:
            lstrcpyA(lpttt->szText, "Ellipse");
            break;
        default:
            lstrcpyA(lpttt->szText, "Shape");
            break;
        }
    }
}

void AppController::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hWnd, &ps);
    editor.OnPaint(hdc);
    EndPaint(hWnd, &ps);
}

void AppController::OnLButtonDown(HWND hWnd, int x, int y)
{
    editor.OnLButtonDown(hWnd, x, y);
}

void AppController::OnMouseMove(HWND hWnd, int x, int y)
{
    editor.OnMouseMove(hWnd, x, y);
}

void AppController::OnLButtonUp(HWND hWnd, int x, int y)
{
    editor.OnLButtonUp(hWnd, x, y);
}

void AppController::OnDestroy(HWND /*hWnd*/)
{
    PostQuitMessage(0);
}