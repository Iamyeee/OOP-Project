#pragma once
#include "shape.h"

class LineOOShape : public LineShape, public EllipseShape
{
public:
    Shape* CloneEmpty() const override { return new LineOOShape(); }
    const wchar_t* GetName() const override { return L"\u041b\u0456\u043d\u0456\u044f \u0437 \u043a\u0440\u0443\u0436\u0435\u0447\u043a\u0430\u043c\u0438"; }
    void Show(HDC hdc) override;
};
