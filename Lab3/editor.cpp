#include "editor.h"

Editor::Editor()
{
    for (int i = 0; i < CAPACITY; ++i)
    {
        pcshape[i] = nullptr;
    }
}

Editor::~Editor()
{
    delete activeDraft;
    activeDraft = nullptr;

    for (int i = 0; i < count; ++i)
    {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }
}

void Editor::SetShapeType(ShapeType type)
{
    currentType = type;
}

void Editor::OnLButtonDown(HWND hWnd, int x, int y)
{
    if (isDrawing || count >= CAPACITY)
    {
        return;
    }

    activeDraft = CreateDraftByType(currentType);
    if (!activeDraft)
    {
        return;
    }

    activeDraft->SetStart(x, y);
    isDrawing = true;
    SetCapture(hWnd);

    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);
    activeDraft->DrawRubberBand(hdc);
    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);
}

void Editor::OnMouseMove(HWND hWnd, int x, int y)
{
    if (!isDrawing || !activeDraft)
    {
        return;
    }

    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);

    activeDraft->DrawRubberBand(hdc);
    activeDraft->SetEnd(x, y);
    activeDraft->DrawRubberBand(hdc);

    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);
}

void Editor::OnLButtonUp(HWND hWnd, int x, int y)
{
    if (!isDrawing || !activeDraft)
    {
        return;
    }

    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);
    activeDraft->DrawRubberBand(hdc);
    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);

    activeDraft->SetEnd(x, y);
    isDrawing = false;
    ReleaseCapture();

    if (count < CAPACITY)
    {
        pcshape[count++] = activeDraft;
        activeDraft = nullptr;
        InvalidateRect(hWnd, nullptr, TRUE);
    }
    else
    {
        delete activeDraft;
        activeDraft = nullptr;
    }
}

void Editor::OnPaint(HDC hdc) const
{
    for (int i = 0; i < count; ++i)
    {
        if (pcshape[i])
        {
            pcshape[i]->Draw(hdc);
        }
    }
}

Shape* ShapeEditor::CreateDraftByType(ShapeType type) const
{
    switch (type)
    {
    case ShapeType::Point:   return new PointShape();
    case ShapeType::Line:    return new LineShape();
    case ShapeType::Rect:    return new RectShape();
    case ShapeType::Ellipse: return new EllipseShape();
    default:                 return new PointShape();
    }
}