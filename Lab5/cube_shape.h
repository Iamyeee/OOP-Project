#pragma once
#include "shape.h"

class CubeShape : public RectShape, public LineShape {
protected:
    void DrawShape(HDC hdc) const override;
public:
    const wchar_t* GetName() const override { return L"Куб"; }
    Shape* CloneEmpty() const override { return new CubeShape(); }
    void Show(HDC hdc) const override { Shape::Show(hdc); }
};