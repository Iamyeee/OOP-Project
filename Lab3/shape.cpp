#include "shape.h"
#include <cstdlib>

namespace
{
    void DrawDottedBlackRubberLine(HDC hdc, int ax, int ay, int bx, int by)
    {
        HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        MoveToEx(hdc, ax, ay, nullptr);
        LineTo(hdc, bx, by);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }

    void DrawDottedBlackRubberRect(HDC hdc, int left, int top, int right, int bottom)
    {
        HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, left, top, right, bottom);
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }

    void DrawDottedBlackRubberEllipse(HDC hdc, int left, int top, int right, int bottom)
    {
        HPEN pen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Ellipse(hdc, left, top, right, bottom);
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
}

void PointShape::Draw(HDC hdc) const
{
    COLORREF black = RGB(0, 0, 0);
    SetPixel(hdc, x1, y1, black);
    SetPixel(hdc, x1 + 1, y1, black);
    SetPixel(hdc, x1, y1 + 1, black);
    SetPixel(hdc, x1 + 1, y1 + 1, black);
}

void PointShape::DrawRubberBand(HDC hdc) const
{
    Draw(hdc);
}

void LineShape::Draw(HDC hdc) const
{
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void LineShape::DrawRubberBand(HDC hdc) const
{
    DrawDottedBlackRubberLine(hdc, x1, y1, x2, y2);
}

void RectShape::Draw(HDC hdc) const
{
    // Вариант 23: ввод от центра к углу, чёрный контур без заливки
    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);
    int left = x1 - dx;
    int top = y1 - dy;
    int right = x1 + dx;
    int bottom = y1 + dy;

    HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, left, top, right, bottom);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void RectShape::DrawRubberBand(HDC hdc) const
{
    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);
    DrawDottedBlackRubberRect(hdc, x1 - dx, y1 - dy, x1 + dx, y1 + dy);
}

void EllipseShape::Draw(HDC hdc) const
{
    
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HBRUSH brush = CreateSolidBrush(RGB(255, 165, 0));
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, brush);

    Ellipse(hdc, x1, y1, x2, y2);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void EllipseShape::DrawRubberBand(HDC hdc) const
{
    DrawDottedBlackRubberEllipse(hdc, x1, y1, x2, y2);
}