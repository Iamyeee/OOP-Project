#pragma once
#include <windows.h>

class Shape {
protected:
    long x1 = 0;
    long y1 = 0;
    long x2 = 0;
    long y2 = 0;
    bool isRubber = false;

    virtual void DrawShape(HDC hdc) const = 0;

public:
    virtual ~Shape() = default;

    void Set(long nx1, long ny1, long nx2, long ny2) {
        x1 = nx1;
        y1 = ny1;
        x2 = nx2;
        y2 = ny2;
    }

    long GetX1() const { return x1; }
    long GetY1() const { return y1; }
    long GetX2() const { return x2; }
    long GetY2() const { return y2; }

    void SetRubber(bool rubber) { isRubber = rubber; }
    bool IsRubber() const { return isRubber; }

    virtual const wchar_t* GetName() const = 0;
    virtual Shape* CloneEmpty() const = 0;
    virtual void Show(HDC hdc) const;
};

class PointShape : public virtual Shape {
protected:
    void DrawShape(HDC hdc) const override;
public:
    const wchar_t* GetName() const override { return L"Точка"; }
    Shape* CloneEmpty() const override { return new PointShape(); }
};

class LineShape : public virtual Shape {
protected:
    void DrawShape(HDC hdc) const override;
public:
    const wchar_t* GetName() const override { return L"Лінія"; }
    Shape* CloneEmpty() const override { return new LineShape(); }
};

class RectShape : public virtual Shape {
protected:
    void DrawShape(HDC hdc) const override;
public:
    const wchar_t* GetName() const override { return L"Прямокутник"; }
    Shape* CloneEmpty() const override { return new RectShape(); }
};

class EllipseShape : public virtual Shape {
protected:
    void DrawShape(HDC hdc) const override;
public:
    const wchar_t* GetName() const override { return L"Еліпс"; }
    Shape* CloneEmpty() const override { return new EllipseShape(); }
};