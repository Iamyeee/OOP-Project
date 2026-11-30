#pragma once
#include <windows.h>
#include "shape.h"
#include "resource_ids.h"

enum class ShapeType
{
    Point = 1,
    Line = 2,
    Rect = 3,
    Ellipse = 4
};

class Editor
{
public:
    static constexpr int CAPACITY = 123; // Ж = 23, N = Ж + 100 = 123

protected:
    Shape* pcshape[CAPACITY]{};
    int count = 0;
    ShapeType currentType = ShapeType::Point;
    bool isDrawing = false;
    Shape* activeDraft = nullptr;

    virtual Shape* CreateDraftByType(ShapeType type) const = 0;

public:
    Editor();
    virtual ~Editor();

    void SetShapeType(ShapeType type);
    ShapeType GetShapeType() const { return currentType; }

    void OnLButtonDown(HWND hWnd, int x, int y);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnLButtonUp(HWND hWnd, int x, int y);
    void OnPaint(HDC hdc) const;
};

class ShapeEditor : public Editor
{
protected:
    Shape* CreateDraftByType(ShapeType type) const override;
};