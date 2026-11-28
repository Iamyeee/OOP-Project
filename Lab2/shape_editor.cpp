#include "shape_editor.h"
#include <cstdio>

ShapeObjectsEditor::~ShapeObjectsEditor()
{
	delete currentEditor;
	ClearShapes();
}

void ShapeObjectsEditor::ClearShapes()
{
	for (int i = 0; i < shapeCount; ++i)
	{
		delete shapes[i];
		shapes[i] = nullptr;
	}
	shapeCount = 0;
}

void ShapeObjectsEditor::SetWindowModeTitle(HWND hWnd, const wchar_t* modeName)
{
	wchar_t title[256];
	swprintf_s(title, L"Lab2 - %s", modeName);
	SetWindowTextW(hWnd, title);
}

void ShapeObjectsEditor::StartPointEditor(HWND hWnd)
{
	delete currentEditor;
	currentEditor = new PointEditor();
	SetWindowModeTitle(hWnd, L"\u041a\u0440\u0430\u043f\u043a\u0430");
}

void ShapeObjectsEditor::StartLineEditor(HWND hWnd)
{
	delete currentEditor;
	currentEditor = new LineEditor();
	SetWindowModeTitle(hWnd, L"\u041b\u0456\u043d\u0456\u044f");
}

void ShapeObjectsEditor::StartRectEditor(HWND hWnd)
{
	delete currentEditor;
	currentEditor = new RectEditor();
	SetWindowModeTitle(hWnd, L"\u041f\u0440\u044f\u043c\u043e\u043a\u0443\u0442\u043d\u0438\u043a");
}

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd)
{
	delete currentEditor;
	currentEditor = new EllipseEditor();
	SetWindowModeTitle(hWnd, L"\u0415\u043b\u0456\u043f\u0441");
}

void ShapeObjectsEditor::OnLBdown(HWND hWnd)
{
	if (currentEditor)
	{
		currentEditor->OnLBdown(hWnd);
	}
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd)
{
	if (currentEditor)
	{
		currentEditor->OnMouseMove(hWnd);
	}
}

void ShapeObjectsEditor::OnLBup(HWND hWnd)
{
	if (!currentEditor)
		return;

	currentEditor->OnLBup(hWnd);

	ShapeEditor* shapeEd = dynamic_cast<ShapeEditor*>(currentEditor);
	if (shapeEd && shapeCount < MAX_SHAPES)
	{
		shapes[shapeCount++] = shapeEd->CreateShape();
		InvalidateRect(hWnd, nullptr, TRUE);
	}
}

void ShapeObjectsEditor::OnPaint(HWND hWnd)
{
	PAINTSTRUCT ps;
	HDC hdc = BeginPaint(hWnd, &ps);

	for (int i = 0; i < shapeCount; ++i)
	{
		if (shapes[i])
		{
			shapes[i]->Show(hdc);
		}
	}

	EndPaint(hWnd, &ps);
}