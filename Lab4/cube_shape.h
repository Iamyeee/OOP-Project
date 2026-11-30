#pragma once
#include "shape.h"

class CubeShape : public LineShape, public RectShape
{
public:
    Shape* CloneEmpty() const override { return new CubeShape(); }
    const wchar_t* GetName() const override { return L"\u041a\u0430\u0440\u043a\u0430\u0441 \u043a\u0443\u0431\u0430"; }
    void Show(HDC hdc) override;
};
