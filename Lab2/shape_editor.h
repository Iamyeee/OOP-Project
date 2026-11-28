#pragma once
#include <windows.h>
#include "editor.h"
#include "shape.h"

constexpr int MAX_SHAPES = 123;

class ShapeObjectsEditor
{
private:
	Shape* shapes[MAX_SHAPES]{};
	int shapeCount = 0;
	Editor* currentEditor = nullptr;

	void SetWindowModeTitle(HWND hWnd, const wchar_t* modeName);
	void ClearShapes();
public:
	~ShapeObjectsEditor();

	void StartPointEditor(HWND hWnd);
	void StartLineEditor(HWND hWnd);
	void StartRectEditor(HWND hWnd);
	void StartEllipseEditor(HWND hWnd);

	void OnLBdown(HWND hWnd);
	void OnLBup(HWND hWnd);
	void OnMouseMove(HWND hWnd);
	void OnPaint(HWND hWnd);
};