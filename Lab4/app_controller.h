#pragma once
#include <windows.h>
#include <commctrl.h>
#include "my_editor.h"

constexpr int IDM_SHAPE_POINT   = 40001;
constexpr int IDM_SHAPE_LINE    = 40002;
constexpr int IDM_SHAPE_RECT    = 40003;
constexpr int IDM_SHAPE_ELLIPSE = 40004;
constexpr int IDM_SHAPE_LINEOO  = 40005;
constexpr int IDM_SHAPE_CUBE    = 40006;

constexpr int IDC_LAB4_TOOLBAR      = 40100;
constexpr int ID_TOOL_SHAPE_POINT   = 40101;
constexpr int ID_TOOL_SHAPE_LINE    = 40102;
constexpr int ID_TOOL_SHAPE_RECT    = 40103;
constexpr int ID_TOOL_SHAPE_ELLIPSE = 40104;
constexpr int ID_TOOL_SHAPE_LINEOO  = 40105;
constexpr int ID_TOOL_SHAPE_CUBE    = 40106;

class AppController
{
private:
    HMENU hMainMenu = nullptr;
    HWND hwndToolBar = nullptr;
    int activeCommandId = IDM_SHAPE_POINT;
    MyEditor& editor;

    void BuildMenu(HWND hWnd);
    void SelectTool(HWND hWnd, int cmdId);
    void SyncToolbarButtons() const;
    void UpdateWindowCaption(HWND hWnd) const;

public:
    explicit AppController(MyEditor& ed);

    void OnCreate(HWND hWnd, HINSTANCE hInst);
    void OnSize(HWND hWnd);
    void OnCommand(HWND hWnd, WPARAM wParam);
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnPaint(HWND hWnd);
    void OnLButtonDown(HWND hWnd, int x, int y);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnLButtonUp(HWND hWnd, int x, int y);
    void OnDestroy(HWND hWnd);
};
