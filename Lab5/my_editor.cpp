#include "my_editor.h"
#include <fstream>

MyEditor::~MyEditor() {
    ClearShapes();
    delete currentPrototype;
    delete rubberShape;
}

MyEditor& MyEditor::getInstance() {
    static MyEditor instance;
    return instance;
}

void MyEditor::LogShapeToFile(const Shape* shape) const {
    if (!shape) return;
    std::wofstream out(L"shapes_log.txt", std::ios::app);
    if (!out.is_open()) return;

    const wchar_t* name = shape->GetName();
    out << (name ? name : L"Shape")
        << L"\t" << shape->GetX1()
        << L"\t" << shape->GetY1()
        << L"\t" << shape->GetX2()
        << L"\t" << shape->GetY2()
        << L"\n";
}

void MyEditor::Start(Shape* prototype) {
    delete currentPrototype;
    currentPrototype = prototype;

    delete rubberShape;
    rubberShape = nullptr;
    isDrawing = false;
}

void MyEditor::OnMouseDown(HWND hwnd, long x, long y) {
    if (!currentPrototype) return;

    delete rubberShape;
    rubberShape = currentPrototype->CloneEmpty();
    if (!rubberShape) return;

    startX = x;
    startY = y;
    isDrawing = true;

    rubberShape->Set(startX, startY, x, y);
    rubberShape->SetRubber(true);
    SetCapture(hwnd);
    InvalidateRect(hwnd, nullptr, TRUE);
}

void MyEditor::OnMouseMove(HWND hwnd, long x, long y) {
    if (!isDrawing || !rubberShape) return;

    rubberShape->Set(startX, startY, x, y);
    rubberShape->SetRubber(true);
    InvalidateRect(hwnd, nullptr, TRUE);
}

void MyEditor::OnMouseUp(HWND hwnd, long x, long y, OnShapeAddedCallback callback, void* userData) {
    if (!isDrawing) return;

    if (GetCapture() == hwnd) {
        ReleaseCapture();
    }

    isDrawing = false;
    delete rubberShape;
    rubberShape = nullptr;

    if (!currentPrototype) return;

    Shape* finished = currentPrototype->CloneEmpty();
    if (!finished) return;

    finished->Set(startX, startY, x, y);
    finished->SetRubber(false);

    shapes.push_back(finished);

    LogShapeToFile(finished);

    if (callback) {
        callback(finished->GetName(), finished->GetX1(), finished->GetY1(), finished->GetX2(), finished->GetY2(), userData);
    }

    InvalidateRect(hwnd, nullptr, TRUE);
}

void MyEditor::OnPaint(HDC hdc) const {
    for (Shape* s : shapes) {
        if (s) {
            s->Show(hdc);
        }
    }

    if (isDrawing && rubberShape) {
        rubberShape->Show(hdc);
    }
}

void MyEditor::ClearShapes() {
    for (Shape* s : shapes) {
        delete s;
    }
    shapes.clear();
}