#pragma once
#include <windows.h>
#include <vector>
#include "shape.h"

typedef void (*OnShapeAddedCallback)(const wchar_t* name, long x1, long y1, long x2, long y2, void* userData);

class MyEditor {
private:
    std::vector<Shape*> shapes;

    Shape* currentPrototype = nullptr;
    Shape* rubberShape = nullptr;
    bool isDrawing = false;
    long startX = 0;
    long startY = 0;
    int activeCommandId = 0;

    MyEditor() = default;
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    void LogShapeToFile(const Shape* shape) const;

public:
    static MyEditor& getInstance();

    void SetActiveCommandId(int cmdId) { activeCommandId = cmdId; }
    int GetActiveCommandId() const { return activeCommandId; }

    void Start(Shape* prototype);
    void OnMouseDown(HWND hwnd, long x, long y);
    void OnMouseMove(HWND hwnd, long x, long y);
    void OnMouseUp(HWND hwnd, long x, long y, OnShapeAddedCallback callback = nullptr, void* userData = nullptr);
    void OnPaint(HDC hdc) const;
    void ClearShapes();
};