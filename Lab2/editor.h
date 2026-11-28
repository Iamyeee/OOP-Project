#pragma once
#include <windows.h>
#include "shape.h"

class Editor
{
public:
	virtual ~Editor() {}
	virtual void OnLBdown(HWND hWnd) = 0;
	virtual void OnLBup(HWND hWnd) = 0;
	virtual void OnMouseMove(HWND hWnd) = 0;
};

class ShapeEditor : public Editor
{
protected:
	long x1, y1, x2, y2;
	bool isDrawing = false;
	void DrawRubberBand(HWND hWnd, long ax, long ay, long bx, long by, int mode);
public:
	void OnLBdown(HWND hWnd) override;
	void OnLBup(HWND hWnd) override;
	void OnMouseMove(HWND hWnd) override;
	virtual Shape* CreateShape() = 0;
	virtual void DrawTrail(HWND hWnd, long ax, long ay, long bx, long by) = 0;
};

class PointEditor : public ShapeEditor
{
public:
	void OnMouseMove(HWND hWnd) override;
	Shape* CreateShape() override;
	void DrawTrail(HWND hWnd, long ax, long ay, long bx, long by) override;
};

class LineEditor : public ShapeEditor
{
public:
	Shape* CreateShape() override;
	void DrawTrail(HWND hWnd, long ax, long ay, long bx, long by) override;
};

class RectEditor : public ShapeEditor
{
public:
	Shape* CreateShape() override;
	void DrawTrail(HWND hWnd, long ax, long ay, long bx, long by) override;
};

class EllipseEditor : public ShapeEditor
{
public:
	Shape* CreateShape() override;
	void DrawTrail(HWND hWnd, long ax, long ay, long bx, long by) override;
};
