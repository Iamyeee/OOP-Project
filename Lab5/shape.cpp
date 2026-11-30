#include "shape.h"

void Shape::Show(HDC hdc) const {
    HPEN hPen = nullptr;
    HBRUSH hOldBrush = static_cast<HBRUSH>(SelectObject(hdc, GetStockObject(NULL_BRUSH)));

    if (isRubber) {
        hPen = CreatePen(PS_DOT, 1, RGB(120, 120, 120));
    } else {
        hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    }

    HPEN hOldPen = static_cast<HPEN>(SelectObject(hdc, hPen));
    DrawShape(hdc);

    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldBrush);
    if (hPen) {
        DeleteObject(hPen);
    }
}

void PointShape::DrawShape(HDC hdc) const {
    int r = 3;
    HBRUSH hBrush = CreateSolidBrush(RGB(200, 0, 0));
    HBRUSH hOld = static_cast<HBRUSH>(SelectObject(hdc, hBrush));
    Ellipse(hdc, x1 - r, y1 - r, x1 + r, y1 + r);
    SelectObject(hdc, hOld);
    DeleteObject(hBrush);
}

void LineShape::DrawShape(HDC hdc) const {
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
}

void RectShape::DrawShape(HDC hdc) const {
    HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 180));
    HBRUSH hOld = static_cast<HBRUSH>(SelectObject(hdc, hBrush));
    Rectangle(hdc, x1, y1, x2, y2);
    SelectObject(hdc, hOld);
    DeleteObject(hBrush);
}

void EllipseShape::DrawShape(HDC hdc) const {
    HBRUSH hBrush = CreateSolidBrush(RGB(255, 190, 220));
    HBRUSH hOld = static_cast<HBRUSH>(SelectObject(hdc, hBrush));
    Ellipse(hdc, x1, y1, x2, y2);
    SelectObject(hdc, hOld);
    DeleteObject(hBrush);
}