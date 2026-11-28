#include "editor.h"
#include <windowsx.h>
#include <cstdlib>

void ShapeEditor::DrawRubberBand(HWND hWnd, long ax, long ay, long bx, long by, int mode)
{
	HDC hdc = GetDC(hWnd);
	int oldRop = SetROP2(hdc, R2_NOTXORPEN);
	HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
	HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
	HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

	if (mode == 1)
	{
		MoveToEx(hdc, ax, ay, nullptr);
		LineTo(hdc, bx, by);
	}
	else if (mode == 2)
	{
		long dx = std::abs(bx - ax);
		long dy = std::abs(by - ay);
		Rectangle(hdc, ax - dx, ay - dy, ax + dx, ay + dy);
	}
	else if (mode == 3)
	{
		Ellipse(hdc, ax, ay, bx, by);
	}

	SelectObject(hdc, hOldBrush);
	SelectObject(hdc, hOldPen);
	DeleteObject(hPen);
	SetROP2(hdc, oldRop);
	ReleaseDC(hWnd, hdc);
}

void ShapeEditor::OnLBdown(HWND hWnd)
{
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	x1 = x2 = pt.x;
	y1 = y2 = pt.y;
	isDrawing = true;
	SetCapture(hWnd);

	DrawTrail(hWnd, x1, y1, x2, y2);
}

void ShapeEditor::OnMouseMove(HWND hWnd)
{
	if (!isDrawing)
		return;

	DrawTrail(hWnd, x1, y1, x2, y2);

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);

	x2 = pt.x;
	y2 = pt.y;

	DrawTrail(hWnd, x1, y1, x2, y2);
}

void ShapeEditor::OnLBup(HWND hWnd)
{
	if (!isDrawing)
		return;

	DrawTrail(hWnd, x1, y1, x2, y2);
	isDrawing = false;
	ReleaseCapture();

	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);
	x2 = pt.x;
	y2 = pt.y;
}

void PointEditor::OnMouseMove(HWND hWnd)
{
}

Shape* PointEditor::CreateShape()
{
	PointShape* p = new PointShape();
	p->Set(x1, y1, x1, y1);
	return p;
}

void PointEditor::DrawTrail(HWND hWnd, long, long, long, long)
{
}

Shape* LineEditor::CreateShape()
{
	LineShape* p = new LineShape();
	p->Set(x1, y1, x2, y2);
	return p;
}

void LineEditor::DrawTrail(HWND hWnd, long ax, long ay, long bx, long by)
{
	DrawRubberBand(hWnd, ax, ay, bx, by, 1);
}

Shape* RectEditor::CreateShape()
{
	RectShape* p = new RectShape();
	p->Set(x1, y1, x2, y2);
	return p;
}

void RectEditor::DrawTrail(HWND hWnd, long ax, long ay, long bx, long by)
{
	DrawRubberBand(hWnd, ax, ay, bx, by, 2);
}

Shape* EllipseEditor::CreateShape()
{
	EllipseShape* p = new EllipseShape();
	p->Set(x1, y1, x2, y2);
	return p;
}

void EllipseEditor::DrawTrail(HWND hWnd, long ax, long ay, long bx, long by)
{
	DrawRubberBand(hWnd, ax, ay, bx, by, 3);
}