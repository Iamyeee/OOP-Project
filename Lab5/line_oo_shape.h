#pragma once
#include "shape.h"

class LineOOShape : public LineShape, public EllipseShape {
protected:
    void DrawShape(HDC hdc) const override;
public:
    const wchar_t* GetName() const override { return L"Лінія з колами"; }
    Shape* CloneEmpty() const override { return new LineOOShape(); }
    void Show(HDC hdc) const override { Shape::Show(hdc); }
};