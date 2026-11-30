#pragma once
#include <windows.h>
#include <commctrl.h>
#include "editor.h"
#include "resource_ids.h"

class AppController
{
private:
    ShapeEditor editor;
    HWND hwndToolBar = nullptr;
    HMENU hMainMenu = nullptr;

    void BuildMenu(HWND hWnd);
    void SyncToolbarButtons() const;
    void UpdateWindowCaption(HWND hWnd) const;

public:
    AppController() = default;
    ~AppController() = default;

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