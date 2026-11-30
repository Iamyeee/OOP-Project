#include "app_controller.h"
#include "shape.h"
#include "line_oo_shape.h"
#include "cube_shape.h"

#pragma comment(lib, "comctl32.lib")

namespace
{
    constexpr int IDM_FILE_EXIT  = 41001;
    constexpr int IDM_HELP_ABOUT = 41002;
}

AppController::AppController(MyEditor& ed)
    : editor(ed)
{
}

void AppController::BuildMenu(HWND hWnd)
{
    hMainMenu = CreateMenu();
    HMENU hFileMenu = CreatePopupMenu();
    HMENU hObjectsMenu = CreatePopupMenu();
    HMENU hHelpMenu = CreatePopupMenu();

    AppendMenuW(hFileMenu, MF_STRING, IDM_FILE_EXIT, L"\u0412\u0438\u0445\u0456\u0434");

    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_POINT, L"\u041a\u0440\u0430\u043f\u043a\u0430");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_LINE, L"\u041b\u0456\u043d\u0456\u044f");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_RECT, L"\u041f\u0440\u044f\u043c\u043e\u043a\u0443\u0442\u043d\u0438\u043a");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_ELLIPSE, L"\u0415\u043b\u0456\u043f\u0441");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_LINEOO, L"\u041b\u0456\u043d\u0456\u044f \u0437 \u043a\u0440\u0443\u0436\u0435\u0447\u043a\u0430\u043c\u0438");
    AppendMenuW(hObjectsMenu, MF_STRING, IDM_SHAPE_CUBE, L"\u041a\u0430\u0440\u043a\u0430\u0441 \u043a\u0443\u0431\u0430");

    AppendMenuW(hHelpMenu, MF_STRING, IDM_HELP_ABOUT, L"\u041f\u0440\u043e \u043f\u0440\u043e\u0433\u0440\u0430\u043c\u0443");

    AppendMenuW(hMainMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hFileMenu), L"\u0424\u0430\u0439\u043b");
    AppendMenuW(hMainMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hObjectsMenu), L"\u041e\u0431\u2019\u0454\u043a\u0442\u0438");
    AppendMenuW(hMainMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hHelpMenu), L"\u0414\u043e\u0432\u0456\u0434\u043a\u0430");

    SetMenu(hWnd, hMainMenu);
}

void AppController::SelectTool(HWND hWnd, int cmdId)
{
    switch (cmdId)
    {
    case IDM_SHAPE_POINT:
    case ID_TOOL_SHAPE_POINT:
        activeCommandId = IDM_SHAPE_POINT;
        editor.Start(new PointShape());
        break;

    case IDM_SHAPE_LINE:
    case ID_TOOL_SHAPE_LINE:
        activeCommandId = IDM_SHAPE_LINE;
        editor.Start(new LineShape());
        break;

    case IDM_SHAPE_RECT:
    case ID_TOOL_SHAPE_RECT:
        activeCommandId = IDM_SHAPE_RECT;
        editor.Start(new RectShape());
        break;

    case IDM_SHAPE_ELLIPSE:
    case ID_TOOL_SHAPE_ELLIPSE:
        activeCommandId = IDM_SHAPE_ELLIPSE;
        editor.Start(new EllipseShape());
        break;

    case IDM_SHAPE_LINEOO:
    case ID_TOOL_SHAPE_LINEOO:
        activeCommandId = IDM_SHAPE_LINEOO;
        editor.Start(new LineOOShape());
        break;

    case IDM_SHAPE_CUBE:
    case ID_TOOL_SHAPE_CUBE:
        activeCommandId = IDM_SHAPE_CUBE;
        editor.Start(new CubeShape());
        break;

    default:
        return;
    }

    SyncToolbarButtons();
    UpdateWindowCaption(hWnd);
}

void AppController::SyncToolbarButtons() const
{
    if (!hwndToolBar)
    {
        return;
    }

    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_POINT,   activeCommandId == IDM_SHAPE_POINT ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_LINE,    activeCommandId == IDM_SHAPE_LINE ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_RECT,    activeCommandId == IDM_SHAPE_RECT ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_ELLIPSE, activeCommandId == IDM_SHAPE_ELLIPSE ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_LINEOO,  activeCommandId == IDM_SHAPE_LINEOO ? TRUE : FALSE);
    SendMessageW(hwndToolBar, TB_CHECKBUTTON, ID_TOOL_SHAPE_CUBE,    activeCommandId == IDM_SHAPE_CUBE ? TRUE : FALSE);
}

void AppController::UpdateWindowCaption(HWND hWnd) const
{
    wchar_t title[256]{};
    wsprintfW(title, L"Lab 4 - \u0412\u0430\u0440\u0456\u0430\u043d\u0442 23 [%s]", editor.GetCurrentShapeName());
    SetWindowTextW(hWnd, title);
}

void AppController::OnCreate(HWND hWnd, HINSTANCE /*hInst*/)
{
    InitCommonControls();
    BuildMenu(hWnd);

    TBBUTTON tbb[6];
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

    tbb[4].iBitmap = STD_FIND;
    tbb[4].fsState = TBSTATE_ENABLED;
    tbb[4].fsStyle = TBSTYLE_BUTTON | TBSTYLE_CHECK;
    tbb[4].idCommand = ID_TOOL_SHAPE_LINEOO;

    tbb[5].iBitmap = STD_PROPERTIES;
    tbb[5].fsState = TBSTATE_ENABLED;
    tbb[5].fsStyle = TBSTYLE_BUTTON | TBSTYLE_CHECK;
    tbb[5].idCommand = ID_TOOL_SHAPE_CUBE;

    hwndToolBar = CreateToolbarEx(
        hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_LAB4_TOOLBAR,
        1,
        HINST_COMMCTRL,
        IDB_STD_SMALL_COLOR,
        tbb,
        6,
        0, 0, 0, 0,
        sizeof(TBBUTTON));

    SelectTool(hWnd, IDM_SHAPE_POINT);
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
    case IDM_SHAPE_LINE:
    case ID_TOOL_SHAPE_LINE:
    case IDM_SHAPE_RECT:
    case ID_TOOL_SHAPE_RECT:
    case IDM_SHAPE_ELLIPSE:
    case ID_TOOL_SHAPE_ELLIPSE:
    case IDM_SHAPE_LINEOO:
    case ID_TOOL_SHAPE_LINEOO:
    case IDM_SHAPE_CUBE:
    case ID_TOOL_SHAPE_CUBE:
        SelectTool(hWnd, wmId);
        break;

    case IDM_FILE_EXIT:
        DestroyWindow(hWnd);
        break;

    case IDM_HELP_ABOUT:
        MessageBoxW(
            hWnd,
            L"\u041b\u0430\u0431\u043e\u0440\u0430\u0442\u043e\u0440\u043d\u0430 \u0440\u043e\u0431\u043e\u0442\u0430 \u21164. \u0412\u0430\u0440\u0456\u0430\u043d\u0442 23 (\u043d\u0435\u043f\u0430\u0440\u043d\u0438\u0439 \u043d\u043e\u043c\u0435\u0440 \u2014 \u0433\u043b\u043e\u0431\u0430\u043b\u044c\u043d\u0438\u0439 \u0441\u0442\u0430\u0442\u0438\u0447\u043d\u0438\u0439 \u043e\u0431'\u0454\u043a\u0442 MyEditor).\n\u041f\u0456\u0434\u0442\u0440\u0438\u043c\u0443\u044e\u0442\u044c\u0441\u044f 6 \u0442\u0438\u043f\u0456\u0432 \u0444\u0456\u0433\u0443\u0440, \u0432\u043a\u043b\u044e\u0447\u043d\u043e \u0437 LineOOShape \u0442\u0430 CubeShape (\u043c\u043d\u043e\u0436\u0438\u043d\u043d\u0435 \u0443\u0441\u043f\u0430\u0434\u043a\u0443\u0432\u0430\u043d\u043d\u044f).",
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

    CheckMenuItem(hPopup, IDM_SHAPE_POINT,   MF_BYCOMMAND | (activeCommandId == IDM_SHAPE_POINT ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_LINE,    MF_BYCOMMAND | (activeCommandId == IDM_SHAPE_LINE ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_RECT,    MF_BYCOMMAND | (activeCommandId == IDM_SHAPE_RECT ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_ELLIPSE, MF_BYCOMMAND | (activeCommandId == IDM_SHAPE_ELLIPSE ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_LINEOO,  MF_BYCOMMAND | (activeCommandId == IDM_SHAPE_LINEOO ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(hPopup, IDM_SHAPE_CUBE,    MF_BYCOMMAND | (activeCommandId == IDM_SHAPE_CUBE ? MF_CHECKED : MF_UNCHECKED));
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
        case ID_TOOL_SHAPE_LINEOO:
            lstrcpyW(lpttt->szText, L"\u041b\u0456\u043d\u0456\u044f \u0437 \u043a\u0440\u0443\u0436\u0435\u0447\u043a\u0430\u043c\u0438");
            break;
        case ID_TOOL_SHAPE_CUBE:
            lstrcpyW(lpttt->szText, L"\u041a\u0430\u0440\u043a\u0430\u0441 \u043a\u0443\u0431\u0430");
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
        case ID_TOOL_SHAPE_POINT:   lstrcpyA(lpttt->szText, "Point"); break;
        case ID_TOOL_SHAPE_LINE:    lstrcpyA(lpttt->szText, "Line"); break;
        case ID_TOOL_SHAPE_RECT:    lstrcpyA(lpttt->szText, "Rectangle"); break;
        case ID_TOOL_SHAPE_ELLIPSE: lstrcpyA(lpttt->szText, "Ellipse"); break;
        case ID_TOOL_SHAPE_LINEOO:  lstrcpyA(lpttt->szText, "Line with circles"); break;
        case ID_TOOL_SHAPE_CUBE:    lstrcpyA(lpttt->szText, "Cube wireframe"); break;
        default:                    lstrcpyA(lpttt->szText, "Shape"); break;
        }
    }
}

void AppController::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hWnd, &ps);
    editor.OnPaint(hWnd, hdc);
    EndPaint(hWnd, &ps);
}

void AppController::OnLButtonDown(HWND hWnd, int x, int y)
{
    editor.OnLBdown(hWnd, x, y);
}

void AppController::OnMouseMove(HWND hWnd, int x, int y)
{
    editor.OnMouseMove(hWnd, x, y);
}

void AppController::OnLButtonUp(HWND hWnd, int x, int y)
{
    editor.OnLBup(hWnd, x, y);
}

void AppController::OnDestroy(HWND /*hWnd*/)
{
    PostQuitMessage(0);
}
