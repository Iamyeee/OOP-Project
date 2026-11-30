// line_oo_shape.cpp
#include "line_oo_shape.h"

void LineOOShape::DrawShape(HDC hdc) const {
    LineShape::DrawShape(hdc);

    int r = 12;
    HBRUSH hBrush = CreateSolidBrush(RGB(180, 220, 255));
    HBRUSH hOld = static_cast<HBRUSH>(SelectObject(hdc, hBrush));

    Ellipse(hdc, x1 - r, y1 - r, x1 + r, y1 + r);
    Ellipse(hdc, x2 - r, y2 - r, x2 + r, y2 + r);

    SelectObject(hdc, hOld);
    DeleteObject(hBrush);
}