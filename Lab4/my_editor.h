#pragma once
#include <windows.h>
#include "shape.h"

class MyEditor
{
private:
    Shape** pshape = nullptr;
    int capacity = 0;
    int count = 0;

    Shape* prototypeShape = nullptr;
    Shape* activeShape = nullptr;
    long startX = 0;
    long startY = 0;
    bool isDrawing = false;

    void EnsureCapacity(int minCapacity);
    void ClearShapes();

public:
    MyEditor();
    ~MyEditor();

    void Start(Shape* newPrototype);
    const wchar_t* GetCurrentShapeName() const;

    void OnLBdown(HWND hWnd, int x, int y);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnLBup(HWND hWnd, int x, int y);
    void OnPaint(HWND hWnd, HDC hdc) const;
};
