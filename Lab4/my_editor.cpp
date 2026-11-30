#include "my_editor.h"

MyEditor::MyEditor() = default;

MyEditor::~MyEditor()
{
    ClearShapes();
    delete[] pshape;
    pshape = nullptr;
    delete activeShape;
    activeShape = nullptr;
    delete prototypeShape;
    prototypeShape = nullptr;
}

void MyEditor::EnsureCapacity(int minCapacity)
{
    if (capacity >= minCapacity)
    {
        return;
    }

    int newCapacity = (capacity == 0) ? 16 : capacity * 2;
    if (newCapacity < minCapacity)
    {
        newCapacity = minCapacity;
    }

    Shape** newArr = new Shape*[newCapacity]{};
    for (int i = 0; i < count; ++i)
    {
        newArr[i] = pshape[i];
    }

    delete[] pshape;
    pshape = newArr;
    capacity = newCapacity;
}

void MyEditor::ClearShapes()
{
    if (!pshape)
    {
        return;
    }

    for (int i = 0; i < count; ++i)
    {
        delete pshape[i];
        pshape[i] = nullptr;
    }
    count = 0;
}

void MyEditor::Start(Shape* newPrototype)
{
    delete prototypeShape;
    prototypeShape = newPrototype;
}

const wchar_t* MyEditor::GetCurrentShapeName() const
{
    return prototypeShape ? prototypeShape->GetName() : L"\u041d\u0435 \u043e\u0431\u0440\u0430\u043d\u043e";
}

void MyEditor::OnLBdown(HWND hWnd, int x, int y)
{
    if (!prototypeShape)
    {
        return;
    }

    delete activeShape;
    startX = x;
    startY = y;
    activeShape = prototypeShape->CloneEmpty();
    activeShape->Set(startX, startY, startX, startY);
    activeShape->SetRubber(true);
    isDrawing = true;

    SetCapture(hWnd);
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnMouseMove(HWND hWnd, int x, int y)
{
    if (!isDrawing || !activeShape)
    {
        return;
    }

    activeShape->Set(startX, startY, x, y);
    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnLBup(HWND hWnd, int x, int y)
{
    if (!isDrawing)
    {
        return;
    }

    isDrawing = false;
    if (GetCapture() == hWnd)
    {
        ReleaseCapture();
    }

    if (activeShape)
    {
        activeShape->Set(startX, startY, x, y);
        activeShape->SetRubber(false);
        EnsureCapacity(count + 1);
        pshape[count++] = activeShape;
        activeShape = nullptr;
    }

    InvalidateRect(hWnd, nullptr, TRUE);
}

void MyEditor::OnPaint(HWND /*hWnd*/, HDC hdc) const
{
    for (int i = 0; i < count; ++i)
    {
        if (pshape[i])
        {
            pshape[i]->Show(hdc);
        }
    }

    if (isDrawing && activeShape)
    {
        activeShape->Show(hdc);
    }
}
