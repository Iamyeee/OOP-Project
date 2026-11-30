#include "shape.h"
#include <algorithm>

void PointShape::Show(HDC hdc)
{
    COLORREF color = RGB(0, 0, 0);
    for (int dy = -1; dy <= 1; ++dy)
    {
        for (int dx = -1; dx <= 1; ++dx)
        {
            SetPixel(hdc, xs1 + dx, ys1 + dy, color);
        }
    }
}

void LineShape::Show(HDC hdc)
{
    HPEN hPen = isRubber
        ? CreatePen(PS_DOT, 1, RGB(0, 0, 0))
        : CreatePen(PS_SOLID, 2, RGB(0, 0, 0));

    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    MoveToEx(hdc, xs1, ys1, nullptr);
    LineTo(hdc, xs2, ys2);
    SelectObject(hdc, oldPen);
    DeleteObject(hPen);
}

void RectShape::Show(HDC hdc)
{
    long dx = xs2 - xs1;
    long dy = ys2 - ys1;
    long left = xs1 - dx;
    long top = ys1 - dy;
    long right = xs1 + dx;
    long bottom = ys1 + dy;

    if (left > right) std::swap(left, right);
    if (top > bottom) std::swap(top, bottom);

    HPEN hPen = isRubber
        ? CreatePen(PS_DOT, 1, RGB(0, 0, 0))
        : CreatePen(PS_SOLID, 2, RGB(0, 0, 0));

    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(HOLLOW_BRUSH));

    Rectangle(hdc, left, top, right, bottom);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(hPen);
}

void EllipseShape::Show(HDC hdc)
{
    long left = xs1;
    long top = ys1;
    long right = xs2;
    long bottom = ys2;

    if (left > right) std::swap(left, right);
    if (top > bottom) std::swap(top, bottom);

    HPEN hPen = isRubber
        ? CreatePen(PS_DOT, 1, RGB(0, 0, 0))
        : CreatePen(PS_SOLID, 2, RGB(0, 0, 0));

    HBRUSH hBrush = isRubber
        ? static_cast<HBRUSH>(GetStockObject(HOLLOW_BRUSH))
        : CreateSolidBrush(RGB(255, 140, 0)); // Помаранчева заливка (як у лаб. 3)

    HGDIOBJ oldPen = SelectObject(hdc, hPen);
    HGDIOBJ oldBrush = SelectObject(hdc, hBrush);

    Ellipse(hdc, left, top, right, bottom);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    if (!isRubber)
    {
        DeleteObject(hBrush);
    }
    DeleteObject(hPen);
}
