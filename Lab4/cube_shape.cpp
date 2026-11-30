#include "cube_shape.h"
#include <algorithm>

void CubeShape::Show(HDC hdc)
{
    long x1 = xs1;
    long y1 = ys1;
    long x2 = xs2;
    long y2 = ys2;

    long left = (std::min)(x1, x2);
    long right = (std::max)(x1, x2);
    long top = (std::min)(y1, y2);
    long bottom = (std::max)(y1, y2);

    long shiftX = (right - left) / 3;
    long shiftY = (bottom - top) / 3;
    if (shiftX < 12) shiftX = 12;
    if (shiftY < 12) shiftY = 12;

    long fLeft = left;
    long fRight = right - shiftX;
    long fTop = top + shiftY;
    long fBottom = bottom;

    long bLeft = left + shiftX;
    long bRight = right;
    long bTop = top;
    long bBottom = bottom - shiftY;

    long fCx = (fLeft + fRight) / 2;
    long fCy = (fTop + fBottom) / 2;
    RectShape::Set(fCx, fCy, fRight, fBottom);
    RectShape::Show(hdc);

    long bCx = (bLeft + bRight) / 2;
    long bCy = (bTop + bBottom) / 2;
    RectShape::Set(bCx, bCy, bRight, bBottom);
    RectShape::Show(hdc);

    LineShape::Set(fLeft, fTop, bLeft, bTop);
    LineShape::Show(hdc);

    LineShape::Set(fRight, fTop, bRight, bTop);
    LineShape::Show(hdc);

    LineShape::Set(fLeft, fBottom, bLeft, bBottom);
    LineShape::Show(hdc);

    LineShape::Set(fRight, fBottom, bRight, bBottom);
    LineShape::Show(hdc);

    Set(x1, y1, x2, y2);
}
