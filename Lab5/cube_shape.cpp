// cube_shape.cpp
#include "cube_shape.h"

void CubeShape::DrawShape(HDC hdc) const {
    long dx = (x2 - x1) / 4;
    long dy = (y2 - y1) / 4;

    long fx1 = x1;
    long fy1 = y1 + dy;
    long fx2 = x2 - dx;
    long fy2 = y2;

    long bx1 = x1 + dx;
    long by1 = y1;
    long bx2 = x2;
    long by2 = y2 - dy;

    Rectangle(hdc, bx1, by1, bx2, by2);
    Rectangle(hdc, fx1, fy1, fx2, fy2);

    MoveToEx(hdc, fx1, fy1, nullptr); LineTo(hdc, bx1, by1);
    MoveToEx(hdc, fx2, fy1, nullptr); LineTo(hdc, bx2, by1);
    MoveToEx(hdc, fx2, fy2, nullptr); LineTo(hdc, bx2, by2);
    MoveToEx(hdc, fx1, fy2, nullptr); LineTo(hdc, bx1, by2);
}